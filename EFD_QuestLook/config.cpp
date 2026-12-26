class CfgPatches
{
	class EFD_QuestLook
	{
		units[] = {};
		weapons[] = {};
		requiredVersion = 0.1;
		requiredAddons[] = {"DZ_Data", "DZ_Scripts", "EFD_Tasks"};
	};
};

class CfgMods
{
	class EFD_QuestLook
	{
		dir = "EFD_QuestLook";
		name = "EFD Quest Look";
		version = "1.0";
		type = "mod";
		dependencies[] = {"Game", "Mission"};
		class defs
		{
			class gameScriptModule
			{
				value = "";
				files[] = {"EFD_QuestLook/Scripts/3_Game"};
			};
			class missionScriptModule
			{
				value = "";
				files[] = {"EFD_QuestLook/Scripts/5_Mission"};
			};
		};
	};
};
