// Copyright Lenin 2026. Proyecto personal — Olas de Beacon Point.

using UnrealBuildTool;
using System.Collections.Generic;

/// <summary>
/// Target del editor. Este es el que usas mientras desarrollas dentro del UE5 Editor.
/// </summary>
public class OlasBeaconPointEditorTarget : TargetRules
{
	public OlasBeaconPointEditorTarget(TargetInfo Target) : base(Target)
	{
		Type = TargetType.Editor;
		DefaultBuildSettings = BuildSettingsVersion.V5;
		IncludeOrderVersion = EngineIncludeOrderVersion.Unreal5_4;

		ExtraModuleNames.Add("OlasBeaconPoint");
	}
}
