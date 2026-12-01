class CfgMods
{
	class SDN_TraderDinamico_Scripts
	{
		dir = "SDN_TraderDinamico_Scripts";
		picture = "";
		action = "";
		hideName = 1;
		hidePicture = 1;
		name = "SDN_TraderDinamico";
		credits = "SDN_MODS";
		author = "SDN_MODS";
		authorID = "0";
		version = "1.0.0";
		extra = 0;
		type = "mod";
		dependencies[] = {"Game", "World", "Mission"};

		class defs
		{
			class gameScriptModule
			{
				value = "";
				files[] = {"SDN_TraderDinamico_Scripts/scripts/3_Game"};
				init = 0;
				register = 1;
			};
			class worldScriptModule
			{
				value = "";
				files[] = {"SDN_TraderDinamico_Scripts/scripts/4_World"};
				init = 0;
				register = 1;
			};
			class missionScriptModule
			{
				value = "";
				files[] = {"SDN_TraderDinamico_Scripts/scripts/5_Mission"};
				init = 0;
				register = 1;
			};
		};
	};
};

class CfgPatches
{
	class SDN_TraderDinamico_Scripts
	{
		units[] = {"SDN_TraderNPC"};
		weapons[] = {};
		requiredVersion = 0.1;
	};
};

class CfgVehicles
{
	class SurvivorBase;

	class SDN_TraderNPC: SurvivorBase
	{
		scope = 2;
		displayName = "Trader";
	};
};
