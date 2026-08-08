// Sarillo Creative Co.

using UnrealBuildTool;
using System.Collections.Generic;

public class ProtoTarget : TargetRules
{
	public ProtoTarget(TargetInfo Target) : base(Target)
	{
		Type = TargetType.Game;
		DefaultBuildSettings = BuildSettingsVersion.V7;

		ExtraModuleNames.AddRange( new string[] { "Proto" } );
	}
}
