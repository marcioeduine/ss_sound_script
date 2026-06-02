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
#include "includes/SoundScript.hpp"
#include <iostream>

Sound	note(const std::string &_note)
{
	return (Sound("piano").note(_note));
}

static void	mix_sound(Sound &song, const Sound &sound, int start_frame,
		float pitch_factor)
{
	song.mix(Sound(sound).pitch(pitch_factor), start_frame);
}

static void	mix_pattern(Sound &song, const Sound *pattern, int size,
		int repeats, float pitch_factor, int &cursor)
{
	const int	step_frames(RATE / 2);

	for (int repeat(0); repeat < repeats; ++repeat)
	{
		for (int i(0); i < size; ++i)
		{
			mix_sound(song, pattern[i], cursor, pitch_factor);
			cursor += step_frames;
		}
	}
}

static void	mix_pattern_reverse(Sound &song, const Sound *pattern, int size,
		int repeats, float pitch_factor, int &cursor)
{
	const int	step_frames(RATE / 2);

	for (int repeat(0); repeat < repeats; ++repeat)
	{
		for (int i(size - 1); i >= 0; --i)
		{
			mix_sound(song, pattern[i], cursor, pitch_factor);
			cursor += step_frames;
		}
	}
}

int	main(void)
{
	Sound	list0[4] = {Sound("kick"), Sound("drum"), Sound("kick"), Sound("hat")};
	Sound	list1[4] = {Sound("hat"), Sound("bass"), Sound("drum"), Sound("cowbell")};
	Sound	piano[8] = {
						note("c4"), note("e4"), note("g4"), note("c5"),
						note("b4"), note("g4"), note("e4"), note("d4")
						};
	Sound	demo("melody_demo");
	float	pitch_factor(0.6f);
	int		cursor[4] = {0};

	mix_pattern(demo, piano, 8, 2, 1.0f, cursor[0]);
	mix_pattern(demo, list0, 4, 4, pitch_factor, cursor[0]);
	mix_pattern_reverse(demo, list1, 4, 4, pitch_factor, cursor[0]);
	cursor[1] = cursor[0];
	cursor[2] = cursor[0];
	cursor[3] = cursor[0];
	mix_pattern(demo, list0, 4, 4, pitch_factor, cursor[1]);
	mix_pattern_reverse(demo, list1, 4, 4, pitch_factor, cursor[2]);
	mix_pattern(demo, piano, 8, 2, 1.0f, cursor[3]);
	std::cout << "Playing melody... Press Enter to stop and save." << std::endl;
	return (demo.play(), std::cin.get(), demo.stop(), demo.save(), 0);
}
