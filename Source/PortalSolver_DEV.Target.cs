// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;
using System.Collections.Generic;

public class PortalSolver_DEVTarget : TargetRules
{
	public PortalSolver_DEVTarget(TargetInfo Target) : base(Target)
	{
		Type = TargetType.Game;
		DefaultBuildSettings = BuildSettingsVersion.V5;
		IncludeOrderVersion = EngineIncludeOrderVersion.Unreal5_5;
		
		ExtraModuleNames.Add("PortalSolver_DEV");
		
		MinCpuArchX64 = MinimumCpuArchitectureX64.None; // Ради тех, кто не смог позволить себе Intel 🫡 UPD: хуйня, Романов, не сработало
	}
}
