#ifndef __INC_METIN2_CSHIELD_DEFINES_H__
#define __INC_METIN2_CSHIELD_DEFINES_H__
#pragma once

#define ENABLE_CSHIELD
#if defined(ENABLE_CSHIELD) && !defined(_DEBUG)
	#define AUTOUPDATE_INTERVAL 120 // sets the update interval in seconds
	#define VERIFICATION_KEY "K7URD5WI782O1E1XRLE4" // sets the verification key
	//#define ENABLE_AUTOBAN // enables autoban if player has too many CShield Async reports
	#define ENABLE_CHECK_ATTACKSPEED_HACK // checks if player is attacking too fast
	#define ENABLE_EXTENDED_CHECK_ATTACKSPEED_HACK // checks if player is attacking too fast and blocks attack packets with a lower threshold
	#define DISABLE_ATTACKSPEED_KICK // disables attackspeed kick
	#define ENABLE_CHECK_MOVESPEED_HACK // checks if player is moving too fast
	#define ENABLE_CHECK_WAIT_HACK // checks if player is using waithack
	#define ENABLE_CAPTCHA 20 // captcha appears every 20 minutes
	#define ENABLE_RANDOM_CAPTCHA // captcha appears randomly between +- 10 minutes of ENABLE_CAPTCHA time
	#define AUTOUPDATE_CAPTCHA_INTERVAL 4 // sets the update interval in hours to receive a new set of captchas
	#define ENABLE_CAPTCHA_WHITELIST // captcha won't be displayed to players you set via webpanel
	// #define WHITELIST_IP // whitelist player IP in pf after client start (needs config adaptions)
	#define REDUCED_LOGS // doesn't log movement speed and async reports anymore

	// Check in your Clientsource CPythonPlayer::SendClickItemPacket for pickup time.
	// It should be s_dwNextTCPTime=dwCurTime + 100; for 100ms delay between the packets.
	// #define ENABLE_CHECK_PICKUP_HACK 100 //checks if player using pickup hack
#endif

#endif