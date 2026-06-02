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

#include "../includes/SoundScript.hpp"

int	main(void)
{
	try
	{
		Sound	kick("kick");
		Sound	snare("snare");
		Sound	drum("drum");
		Sound	clap("clap");
		Sound	hat("hat");
		Sound	open_hat("open_hat");
		Sound	crash("crash");
		Sound	rim("rim");
		Sound	shaker("shaker");
		Sound	conga("conga");
		Sound	piano("piano");
		Sound	cowbell("cowbell");
		Sound	bass("bass");

		kick.save();
		snare.save();
		drum.save();
		clap.save();
		hat.save();
		open_hat.save();
		crash.save();
		rim.save();
		shaker.save();
		conga.save();
		piano.save();
		cowbell.save();
		bass.save();
	}
	catch (const std::exception &e)
	{
		return (std::cerr << e.what() << std::endl, 1);
	}
	return (0);
}
