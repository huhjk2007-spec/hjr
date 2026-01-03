#ifndef __INC_METIN2_GAME_LOCALE_H__
#define __INC_METIN2_GAME_LOCALE_H__

extern "C"
{
	void locale_init(const char *filename);
	const char *locale_find(const char *string);

	void locale_item_name_init(const char* filename);
	const char* locale_item_name_find(DWORD vnum);
	
	void locale_mob_name_init(const char* filename);
	const char* locale_mob_name_find(DWORD vnum);

	extern int g_iUseLocale;

#define LC_TEXT(str) locale_find(str)
#define LC_LOCALE_ITEM_NAME_TEXT(vnum) locale_item_name_find(vnum)
#define LC_LOCALE_MOB_NAME_TEXT(vnum) locale_mob_name_find(vnum)
};

#endif
//martysama0134's 2022
