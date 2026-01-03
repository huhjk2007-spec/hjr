#include "stdafx.h"
#include <iostream>
#include <fstream>

const char* errorType(BYTE Type)
{
	switch(Type)
	{
		case 0:
			return "0x000"; // ملف غير معروف داخل مجلد اللعبة
		//////////////////////////////////////////////////
		case 1:
			return "0x001"; // اسم نافذة موجود داخل اللستة المحظورة
		case 2:
			return "0x002"; // اسم نافذة أطول من المطلوب
		case 3:
			return "0x003"; // اسم نافذة يحتوي على أكثر من 3 رموز
		//////////////////////////////////////////////////
		case 4:
			return "0x004"; // اسم عملية موجود داخل اللستة المحظورة
		case 5:
			return "0x005"; // اسم عملية يحتوي على أكثر من 8 أرقام
		case 6:
			return "0x006"; // اسم عملية مشبوه
		case 7:
			return "0x007"; // تم تشغيل الكلاينت في وضع Debug
		case 8:
			return "0x008"; // مشاكل في الحصول على عمليات العميل
		case 9:
			return "0x009"; // اسم عملية يحتوي على أكثر من 3 رموز
		//////////////////////////////////////////////////
		case 10:
			return "0x010"; // تغيير في ال DLL الخاصة بالكلاينت
		//////////////////////////////////////////////////
		case 11:
			return "0x011"; // جهاز وهمي
		//////////////////////////////////////////////////
		case 12:
			return "0x012"; // سرعة هجوم زائدة
		case 13:
			return "0x013"; // سرعة تحرك زائدة
		//////////////////////////////////////////////////
		case 14:
			return "0x014"; // أوامر من خارج الكلاينت
		//////////////////////////////////////////////////
		case 15:
			return "0x015"; // تغييرات في الذاكرة - CRC
		case 16:
			return "0x016";// تغييرات في الذاكرة - Honeypots
		default:
			return "0xff";
	}
}

void metaLog(const char* logMessage, BYTE Type) {
	std::ofstream logFile("metalog.dlg", std::ios::app);

	if (logFile.is_open()) {
		logFile << "[MetaShield] " << logMessage << " " << errorType(Type) << std::endl;
		logFile.close();
	} else {
		TraceError("Failed To Open Log File");
	}
	//TraceError("[MetaShield] %s %s", logMessage, errorType(Type));
	
	TerminateProcess(GetCurrentProcess(), 0);

}