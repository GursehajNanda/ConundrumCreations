// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;

public class A1_Mohammad_Tarif : ModuleRules
{
	public A1_Mohammad_Tarif(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

		PublicDependencyModuleNames.AddRange(new string[] { "Core", "CoreUObject", "Engine", "InputCore", "HeadMountedDisplay", "EnhancedInput", "UMG", "ApplicationCore", "MoviePlayer", "AchievementSystem" });  
	}
}
