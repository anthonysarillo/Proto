// Sarillo Creative Co.

using UnrealBuildTool;
using System.Collections.Generic;

public class ProtoEditorTarget : TargetRules
{
	public ProtoEditorTarget(TargetInfo Target) : base(Target)
	{
		Type = TargetType.Editor;
		DefaultBuildSettings = BuildSettingsVersion.V7;

		ExtraModuleNames.AddRange( new string[] { "Proto" } );
	}
}
