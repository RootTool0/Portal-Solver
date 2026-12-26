using UnrealBuildTool;

public class PortalSolverEditor : ModuleRules
{
	public PortalSolverEditor(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

		PublicDependencyModuleNames.AddRange(new string[]
		{
			"Core", "CoreUObject", "Engine", "UnrealEd", "Slate", "SlateCore", "PlacementMode"
		});
/*
		PrivateDependencyModuleNames.AddRange(new string[]
		{
			"EditorStyle",
			"LevelEditor",
			"PropertyEditor",
			"Projects",
			"AssetTools"
			//"PortalSolver_DEV" // <-- если надо обращаться к основному модулю
		});
		*/

		PrivateDependencyModuleNames.AddRange(new string[]
		{
			"UnrealEd",
			"PlacementMode",
			"Slate",
			"SlateCore",
			"EditorStyle",
			"EditorWidgets", 
			"PortalSolver_DEV"
		});
	}
}