// Copyright Epic Games, Inc. All Rights Reserved.

using System.IO;
using UnrealBuildTool;

public class PortalSolver_DEV : ModuleRules
{
	public PortalSolver_DEV(ReadOnlyTargetRules Target) : base(Target)
	{
		PrivateDependencyModuleNames.AddRange(new string[] { "PerfCounters" });
		PCHUsage = PCHUsageMode.Default;
		PrivatePCHHeaderFile = "PortalSolver_DEV.h";
		
		if (Target.bBuildEditor)
		{
			PrivateDependencyModuleNames.Add("UnrealEd");
		}
		
		PublicDependencyModuleNames.AddRange(new string[] 
		{ 
			"Core", "CoreUObject", "Engine", 
			"InputCore", 
			"HTTP", "Sockets",
			"UMG", "Slate", "SlateCore", 
			"Json", "JsonUtilities"
		});
		
		if (Target.Platform == UnrealTargetPlatform.Win64)
		{
			string Path = System.IO.Path.GetFullPath(System.IO.Path.Combine(ModuleDirectory, "../ThirdParty/DiscordRpc"));
    
			PublicIncludePaths.Add(Path);
			PublicDefinitions.Add("DISCORD_DYNAMIC_LIB=1");

			// 1. Указываем путь к .lib файлу импорта
			PublicAdditionalLibraries.Add(System.IO.Path.Combine(Path, "discord-rpc.lib"));

			// 2. Включаем отложенную загрузку
			PublicDelayLoadDLLs.Add("discord-rpc.dll");

			// 3. Копируем DLL в Binaries проекта
			RuntimeDependencies.Add("$(ProjectDir)/Binaries/Win64/discord-rpc.dll", System.IO.Path.Combine(Path, "discord-rpc.dll"));
		}
		
		/*
		if (Target.Platform == UnrealTargetPlatform.Win64)
		{
			var Path = System.IO.Path.GetFullPath(System.IO.Path.Combine(ModuleDirectory, "../ThirdParty/DiscordRpc"));
			
			PublicIncludePaths.Add(Path);
			PublicAdditionalLibraries.Add(System.IO.Path.Combine(Path, "discord-rpc.lib"));
			RuntimeDependencies.Add("$(BinaryOutputDir)/discord-rpc.dll", System.IO.Path.Combine(Path, "discord-rpc.dll"));
			
			// PublicDelayLoadDLLs.Add("discord-rpc.dll");
			PublicDefinitions.Add("DISCORD_DYNAMIC_LIB=1");
		}
		*/
		
        // PublicIncludePaths.Add(Path.Combine(Path.GetFullPath(Path.Combine(ModuleDirectory, "..", "..", "Source", "ThirdParty", "DiscordRpcLibrary")), "Include"));
	}
}
