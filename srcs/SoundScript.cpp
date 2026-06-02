/* ************************************************************************** */
/*                                                                            */
/*                                                       ::::::::   ::::::::  */
/*    main.cpp                                         :+:    :+: :+:    :+:  */
/*                                                    +:+        +:+          */
/*    By: Ser Superior <marcioeduine@gmail.com>      +#++:++#++ +#++:++#++    */
/*                                                         +#+        +#+     */
/*    Created: 2026/06/02 21:45:53 by Ser Superior #+#    #+# #+#    #+#      */
/*    Updated: 2026/06/02 21:45:53 by Ser Superior ########   ########        */
/*                                                                            */
/* ************************************************************************** */

#define MINIAUDIO_IMPLEMENTATION
#include "SoundScript.hpp"
#include <stdexcept>

void	ss_error(const t_text &msg, int fd)
{
	if (fd == 1)
		std::cout << msg << std::endl;
	else if (not fd)
		std::cerr << msg << std::endl;
}

static void sound_playback_callback(ma_device* pDevice, void* pOutput, const void* pInput, ma_uint32 frameCount)
{
	Sound* pSound(NULL);
	float* pOut(NULL);
	float* pBuffer(NULL);
	int total_frames(0);
	int current_frame(0);
	bool looping(false);
	ma_uint32 i(0);

	(void)pInput;
	pSound = (Sound*)pDevice->pUserData;
	if (!pSound)
		return;

	pOut = (float*)pOutput;
	pBuffer = pSound->get_audio_buffer();
	total_frames = pSound->get_number_of_frames();
	current_frame = pSound->get_playback_frame();
	looping = pSound->is_looping();

	if (!pBuffer || total_frames <= 0)
	{
		for (i = 0; i < frameCount; ++i)
		{
			pOut[i * 2] = 0.0f;
			pOut[i * 2 + 1] = 0.0f;
		}
		return;
	}

	for (i = 0; i < frameCount; ++i)
	{
		if (current_frame < total_frames)
		{
			pOut[i * 2] = pBuffer[current_frame * 2];
			pOut[i * 2 + 1] = pBuffer[current_frame * 2 + 1];
			current_frame++;
		}
		else
		{
			if (looping)
			{
				current_frame = 0;
				pOut[i * 2] = pBuffer[current_frame * 2];
				pOut[i * 2 + 1] = pBuffer[current_frame * 2 + 1];
				current_frame++;
			}
			else
			{
				pOut[i * 2] = 0.0f;
				pOut[i * 2 + 1] = 0.0f;
			}
		}
	}
	pSound->set_playback_frame(current_frame);
}

Sound::Sound(void) : Sample(""), pDevice(NULL), playback_frame(0), looping(false), base_type("")
{
}

Sound::Sound(const t_text &_type, float _pitch_factor) : Sample(_type, _pitch_factor), pDevice(NULL), playback_frame(0), looping(false), base_type(_type)
{
}

Sound::Sound(const Sound &object) : Sample(object), pDevice(NULL), playback_frame(0), looping(false), base_type(object.base_type)
{
	*this = object;
}

Sound &Sound::operator=(const Sound &object)
{
	if (this != &object)
	{
		stop();
		Sample::operator=(object);
		playback_frame = object.playback_frame;
		looping = object.looping;
		base_type = object.base_type;
	}
	return *this;
}

Sound::~Sound(void)
{
	stop();
}

Sound &Sound::note(const std::string &note_name)
{
	Sample temp(base_type + "_" + note_name);
	Sample::operator=(temp);
	return *this;
}

Sound &Sound::pitch(float factor)
{
	int new_number_of_frames(0);
	float* new_buffer(NULL);
	float pos(0.0f);
	int idx1(0);
	int idx2(0);
	float t(0.0f);

	if (factor <= 0.0f or number_of_frames < 1 or not audio_buffer)
		return *this;

	new_number_of_frames = number_of_frames / factor;
	if (new_number_of_frames <= 0)
		return *this;

	new_buffer = new float[new_number_of_frames * 2];
	if (not new_buffer)
		throw std::runtime_error(ERROR_ALLOC);

	for (int i(0); i < new_number_of_frames; ++i)
	{
		pos = i * factor;
		idx1 = (int)pos;
		idx2 = idx1 + 1;
		if (idx2 >= number_of_frames)
			idx2 = number_of_frames - 1;
		if (idx1 >= number_of_frames)
			idx1 = number_of_frames - 1;

		t = pos - idx1;

		new_buffer[i * 2] = (1.0f - t) * audio_buffer[idx1 * 2] + t * audio_buffer[idx2 * 2];
		new_buffer[i * 2 + 1] = (1.0f - t) * audio_buffer[idx1 * 2 + 1] + t * audio_buffer[idx2 * 2 + 1];
	}

	delete[] audio_buffer;
	audio_buffer = new_buffer;
	number_of_frames = new_number_of_frames;
	pitch_factor *= factor;

	return *this;
}

Sound &Sound::volume(float factor)
{
	int	total_samples(number_of_frames * 2);

	if ((not audio_buffer) xor (number_of_frames < 1))
		return (*this);
	for (int i(0); i < total_samples; ++i)
		audio_buffer[i] *= factor;
	return (*this);
}

Sound &Sound::loop(bool flag)
{
	return (looping = flag, *this);
}

Sound &Sound::save(void)
{
	return (Sample::save(), *this);
}

Sound &Sound::play(void)
{
	ma_device* pDev(NULL);
	ma_device_config config(ma_device_config_init(ma_device_type_playback));

	if (pDevice != NULL)
		stop();
	pDev = new ma_device();
	config.playback.format   = ma_format_f32;
	config.playback.channels = 2;
	config.sampleRate        = RATE;
	config.dataCallback      = sound_playback_callback;
	config.pUserData         = this;
	if (ma_device_init(NULL, &config, pDev) != MA_SUCCESS)
	{
		delete pDev;
		pDevice = NULL;
		return (*this);
	}
	playback_frame = 0;
	if (ma_device_start(pDev) != MA_SUCCESS)
	{
		ma_device_uninit(pDev);
		delete pDev;
		pDevice = NULL;
		return (*this);
	}
	return (pDevice = pDev, *this);
}

Sound &Sound::stop(void)
{
	ma_device* pDev(NULL);

	if (pDevice)
	{
		pDev = (ma_device*)pDevice;
		ma_device_stop(pDev);
		ma_device_uninit(pDev);
		delete pDev;
		pDevice = NULL;
	}
	return (*this);
}

void *Sound::get_device(void) const
{
	return (pDevice);
}

int Sound::get_playback_frame(void) const
{
	return (playback_frame);
}

void Sound::set_playback_frame(int frame)
{
	playback_frame = frame;
}

bool Sound::is_looping(void) const
{
	return (looping);
}
