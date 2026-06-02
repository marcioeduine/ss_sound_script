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

#ifndef SOUND_SCRIPT_HPP
# define SOUND_SCRIPT_HPP

# include <cstdlib>
# include <string>
# include "Sample.hpp"
# include "miniaudio.h"

typedef std::string t_text;

class	Sound : public Sample
{
	private:
		void	*pDevice;
		int		playback_frame;
		bool	looping;
		t_text	base_type;

		Sound(void);
	public:
		Sound(const t_text &_type, float _pitch_factor = 1.0f);
		Sound(const Sound &object);
		Sound	&operator=(const Sound &object);
		~Sound(void);

		Sound	&note(const std::string &note_name);
		Sound	&pitch(float factor);
		Sound	&volume(float factor);
		Sound	&loop(bool flag = true);
		Sound	&play(void);
		Sound	&stop(void);
		Sound	&save(void);

		void	*get_device(void) const;
		int		get_playback_frame(void) const;
		void	set_playback_frame(int frame);
		bool	is_looping(void) const;
};

void	ss_error(const t_text &msg, int fd = 1);

#endif
