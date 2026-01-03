#include "stdafx.h"
#include "PythonrootlibManager.h"
#include <Python27/Python.h>
#ifdef _DEBUG
	#pragma comment (lib, "rootlib_d.lib")
#else
	#pragma comment (lib, "rootlib.lib")
#endif

struct rootlib_SMethodDef
{
	const char* func_name;
	void (*func)();
};

PyMODINIT_FUNC initcalendar();
PyMODINIT_FUNC initcolorInfo();
PyMODINIT_FUNC initconsoleModule();
PyMODINIT_FUNC initconstInfo();
PyMODINIT_FUNC initdebugInfo();
PyMODINIT_FUNC initdragon_soul_refine_settings();
PyMODINIT_FUNC initemotion();
PyMODINIT_FUNC initexception();
PyMODINIT_FUNC initgame();
PyMODINIT_FUNC initingamewikiui();
PyMODINIT_FUNC initinterfaceModule();
PyMODINIT_FUNC initintroCreate();
PyMODINIT_FUNC initintroEmpire();
PyMODINIT_FUNC initintroLoading();
PyMODINIT_FUNC initintroLogin();
PyMODINIT_FUNC initintroLogo();
PyMODINIT_FUNC initintroSelect();
PyMODINIT_FUNC initloadergui();
PyMODINIT_FUNC initlocaleInfo();
PyMODINIT_FUNC initmouseModule();
PyMODINIT_FUNC initmusicInfo();
PyMODINIT_FUNC initnetworkModule();
PyMODINIT_FUNC initplayerSettingModule();
PyMODINIT_FUNC initPrototype();
PyMODINIT_FUNC initserverCommandParser();
PyMODINIT_FUNC initserverInfo();
PyMODINIT_FUNC initshortcuts_helper();
PyMODINIT_FUNC initskybox();
PyMODINIT_FUNC initstringCommander();
PyMODINIT_FUNC initsystem();
PyMODINIT_FUNC inittest_affect();
PyMODINIT_FUNC initui();
PyMODINIT_FUNC inituiacce();
PyMODINIT_FUNC inituiadmintool();
PyMODINIT_FUNC inituiAffectShower();
PyMODINIT_FUNC inituiAttachMetin();
PyMODINIT_FUNC inituiaura();
PyMODINIT_FUNC inituiAutoban();
PyMODINIT_FUNC inituibiologmanager();
PyMODINIT_FUNC inituibookreader();
PyMODINIT_FUNC inituiCandidate();
PyMODINIT_FUNC inituicaptcha();
PyMODINIT_FUNC inituiCharacter();
PyMODINIT_FUNC inituicharacterdetails();
PyMODINIT_FUNC inituiChat();
PyMODINIT_FUNC inituichestdropinfo();
PyMODINIT_FUNC inituiCommon();
PyMODINIT_FUNC inituiCube();
PyMODINIT_FUNC inituicuberenewal();
PyMODINIT_FUNC inituiDragonSoul();
PyMODINIT_FUNC inituidungeoninfo();
PyMODINIT_FUNC inituiEquipmentDialog();
PyMODINIT_FUNC inituievent();
PyMODINIT_FUNC inituieventcalendar();
PyMODINIT_FUNC inituiEx();
PyMODINIT_FUNC inituiExchange();
PyMODINIT_FUNC inituifastreading();
PyMODINIT_FUNC inituiGameButton();
PyMODINIT_FUNC inituiGameOption();
PyMODINIT_FUNC inituigemshop();
PyMODINIT_FUNC inituiGuild();
PyMODINIT_FUNC inituiHelp();
PyMODINIT_FUNC inituiHuntingMissions();
PyMODINIT_FUNC inituiInventory();
PyMODINIT_FUNC inituiitemshopnew();
PyMODINIT_FUNC inituiMapNameShower();
PyMODINIT_FUNC inituiMessenger();
PyMODINIT_FUNC inituiminigamebnw();
PyMODINIT_FUNC inituiminigamecatchking();
PyMODINIT_FUNC inituiminigamefishevent();
PyMODINIT_FUNC inituiminigamerumi();
PyMODINIT_FUNC inituiMiniMap();
PyMODINIT_FUNC inituiofflineshop();
PyMODINIT_FUNC inituiofflineshop1();
PyMODINIT_FUNC inituiofflineshop_history();
PyMODINIT_FUNC inituiOption();
PyMODINIT_FUNC inituioptionex();
PyMODINIT_FUNC inituiParty();
PyMODINIT_FUNC inituipartywar();
PyMODINIT_FUNC inituipetinfo();
PyMODINIT_FUNC inituiPhaseCurtain();
PyMODINIT_FUNC inituiPickMoney();
PyMODINIT_FUNC inituiPlayerGauge();
PyMODINIT_FUNC inituiPointReset();
PyMODINIT_FUNC inituipreview();
PyMODINIT_FUNC inituiPrivateShopBuilder();
PyMODINIT_FUNC inituiQuest();
PyMODINIT_FUNC inituirankinfo();
PyMODINIT_FUNC inituiRefine();
PyMODINIT_FUNC inituiremoteshop();
PyMODINIT_FUNC inituirendertarget();
PyMODINIT_FUNC inituiRestart();
PyMODINIT_FUNC inituiSafebox();
PyMODINIT_FUNC inituiScriptLocale();
PyMODINIT_FUNC inituiselectitem();
PyMODINIT_FUNC inituiselectitemex();
PyMODINIT_FUNC inituiselectjob();
PyMODINIT_FUNC inituiSelectMusic();
PyMODINIT_FUNC inituishamansystem();
PyMODINIT_FUNC inituiShop();
PyMODINIT_FUNC inituishopsearch();
PyMODINIT_FUNC inituiswitchbot();
PyMODINIT_FUNC inituiSystem();
PyMODINIT_FUNC inituiSystemOption();
PyMODINIT_FUNC inituiTarget();
PyMODINIT_FUNC inituiTaskBar();
PyMODINIT_FUNC inituiteleportpanel();
PyMODINIT_FUNC inituiTip();
PyMODINIT_FUNC inituiToolTip();
PyMODINIT_FUNC inituiUploadMark();
PyMODINIT_FUNC inituiWeb();
PyMODINIT_FUNC inituiWhisper();
PyMODINIT_FUNC inituiwiki();
PyMODINIT_FUNC initui_ex();
PyMODINIT_FUNC initui_modern_controls();
PyMODINIT_FUNC initutils();
PyMODINIT_FUNC initwikiconfig();
PyMODINIT_FUNC initwikiui();

rootlib_SMethodDef rootlib_init_methods[] =
{
	{ "calendar", initcalendar },
	{ "colorInfo", initcolorInfo },
	{ "consoleModule", initconsoleModule },
	{ "constInfo", initconstInfo },
	{ "debugInfo", initdebugInfo },
	{ "dragon_soul_refine_settings", initdragon_soul_refine_settings },
	{ "emotion", initemotion },
	{ "exception", initexception },
	{ "game", initgame },
	{ "ingamewikiui", initingamewikiui },
	{ "interfaceModule", initinterfaceModule },
	{ "introCreate", initintroCreate },
	{ "introEmpire", initintroEmpire },
	{ "introLoading", initintroLoading },
	{ "introLogin", initintroLogin },
	{ "introLogo", initintroLogo },
	{ "introSelect", initintroSelect },
	{ "loadergui", initloadergui },
	{ "localeInfo", initlocaleInfo },
	{ "mouseModule", initmouseModule },
	{ "musicInfo", initmusicInfo },
	{ "networkModule", initnetworkModule },
	{ "playerSettingModule", initplayerSettingModule },
	{ "Prototype", initPrototype },
	{ "serverCommandParser", initserverCommandParser },
	{ "serverInfo", initserverInfo },
	{ "shortcuts_helper", initshortcuts_helper },
	{ "skybox", initskybox },
	{ "stringCommander", initstringCommander },
	{ "system", initsystem },
	{ "test_affect", inittest_affect },
	{ "ui", initui },
	{ "uiacce", inituiacce },
	{ "uiadmintool", inituiadmintool },
	{ "uiAffectShower", inituiAffectShower },
	{ "uiAttachMetin", inituiAttachMetin },
	{ "uiaura", inituiaura },
	{ "uiAutoban", inituiAutoban },
	{ "uibiologmanager", inituibiologmanager },
	{ "uibookreader", inituibookreader },
	{ "uiCandidate", inituiCandidate },
	{ "uicaptcha", inituicaptcha },
	{ "uiCharacter", inituiCharacter },
	{ "uicharacterdetails", inituicharacterdetails },
	{ "uiChat", inituiChat },
	{ "uichestdropinfo", inituichestdropinfo },
	{ "uiCommon", inituiCommon },
	{ "uiCube", inituiCube },
	{ "uicuberenewal", inituicuberenewal },
	{ "uiDragonSoul", inituiDragonSoul },
	{ "uidungeoninfo", inituidungeoninfo },
	{ "uiEquipmentDialog", inituiEquipmentDialog },
	{ "uievent", inituievent },
	{ "uieventcalendar", inituieventcalendar },
	{ "uiEx", inituiEx },
	{ "uiExchange", inituiExchange },
	{ "uifastreading", inituifastreading },
	{ "uiGameButton", inituiGameButton },
	{ "uiGameOption", inituiGameOption },
	{ "uigemshop", inituigemshop },
	{ "uiGuild", inituiGuild },
	{ "uiHelp", inituiHelp },
	{ "uiHuntingMissions", inituiHuntingMissions },
	{ "uiInventory", inituiInventory },
	{ "uiitemshopnew", inituiitemshopnew },
	{ "uiMapNameShower", inituiMapNameShower },
	{ "uiMessenger", inituiMessenger },
	{ "uiminigamebnw", inituiminigamebnw },
	{ "uiminigamecatchking", inituiminigamecatchking },
	{ "uiminigamefishevent", inituiminigamefishevent },
	{ "uiminigamerumi", inituiminigamerumi },
	{ "uiMiniMap", inituiMiniMap },
	{ "uiofflineshop", inituiofflineshop },
	{ "uiofflineshop1", inituiofflineshop1 },
	{ "uiofflineshop_history", inituiofflineshop_history },
	{ "uiOption", inituiOption },
	{ "uioptionex", inituioptionex },
	{ "uiParty", inituiParty },
	{ "uipartywar", inituipartywar },
	{ "uipetinfo", inituipetinfo },
	{ "uiPhaseCurtain", inituiPhaseCurtain },
	{ "uiPickMoney", inituiPickMoney },
	{ "uiPlayerGauge", inituiPlayerGauge },
	{ "uiPointReset", inituiPointReset },
	{ "uipreview", inituipreview },
	{ "uiPrivateShopBuilder", inituiPrivateShopBuilder },
	{ "uiQuest", inituiQuest },
	{ "uirankinfo", inituirankinfo },
	{ "uiRefine", inituiRefine },
	{ "uiremoteshop", inituiremoteshop },
	{ "uirendertarget", inituirendertarget },
	{ "uiRestart", inituiRestart },
	{ "uiSafebox", inituiSafebox },
	{ "uiScriptLocale", inituiScriptLocale },
	{ "uiselectitem", inituiselectitem },
	{ "uiselectitemex", inituiselectitemex },
	{ "uiselectjob", inituiselectjob },
	{ "uiSelectMusic", inituiSelectMusic },
	{ "uishamansystem", inituishamansystem },
	{ "uiShop", inituiShop },
	{ "uishopsearch", inituishopsearch },
	{ "uiswitchbot", inituiswitchbot },
	{ "uiSystem", inituiSystem },
	{ "uiSystemOption", inituiSystemOption },
	{ "uiTarget", inituiTarget },
	{ "uiTaskBar", inituiTaskBar },
	{ "uiteleportpanel", inituiteleportpanel },
	{ "uiTip", inituiTip },
	{ "uiToolTip", inituiToolTip },
	{ "uiUploadMark", inituiUploadMark },
	{ "uiWeb", inituiWeb },
	{ "uiWhisper", inituiWhisper },
	//{ "uiwiki", inituiwiki },
	{ "ui_ex", initui_ex },
	{ "ui_modern_controls", initui_modern_controls },
	{ "utils", initutils },
	{ "wikiconfig", initwikiconfig },
	{ "wikiui", initwikiui },
	{ NULL, NULL },
};

static PyObject* rootlib_isExist(PyObject* self, PyObject* args)
{
	char* func_name;

	if (!PyArg_ParseTuple(args, "s", &func_name))
		return NULL;

	for (int i = 0; NULL != rootlib_init_methods[i].func_name; i++)
	{
		if (0 == _stricmp(rootlib_init_methods[i].func_name, func_name))
		{
			return Py_BuildValue("i", 1);
		}
	}
	return Py_BuildValue("i", 0);
}

static PyObject* rootlib_moduleImport(PyObject* self, PyObject* args)
{
	char* func_name;

	if (!PyArg_ParseTuple(args, "s", &func_name))
		return NULL;

	for (int i = 0; NULL != rootlib_init_methods[i].func_name; i++)
	{
		if (0 == _stricmp(rootlib_init_methods[i].func_name, func_name))
		{
			rootlib_init_methods[i].func();
			if (PyErr_Occurred())
				return NULL;
			PyObject* m = PyDict_GetItemString(PyImport_GetModuleDict(), rootlib_init_methods[i].func_name);
			if (m == NULL) {
				PyErr_SetString(PyExc_SystemError,
					"dynamic module not initialized properly");
				return NULL;
			}
			Py_INCREF(m);
			return Py_BuildValue("S", m);
		}
	}
	return NULL;
}

static PyObject* rootlib_getList(PyObject* self, PyObject* args)
{
	int iTupleSize = 0;
	while (NULL != rootlib_init_methods[iTupleSize].func_name) { iTupleSize++; }

	PyObject* retTuple = PyTuple_New(iTupleSize);
	for (int i = 0; NULL != rootlib_init_methods[i].func_name; i++)
	{
		PyObject* retSubString = PyString_FromString(rootlib_init_methods[i].func_name);
		PyTuple_SetItem(retTuple, i, retSubString);
	}
	return retTuple;
}

void initrootlibManager()
{
	static struct PyMethodDef methods[] =
	{
		{"isExist", rootlib_isExist, METH_VARARGS},
		{"moduleImport", rootlib_moduleImport, METH_VARARGS},
		{"getList", rootlib_getList, METH_VARARGS},
		{NULL, NULL},
	};

	PyObject* m;
	m = Py_InitModule("rootlib", methods);
}
