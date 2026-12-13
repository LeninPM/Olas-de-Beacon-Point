// Copyright Lenin 2026. Proyecto personal — Olas de Beacon Point.

using UnrealBuildTool;
using System.Collections.Generic;

/// <summary>
/// Target del juego (build standalone / packaged). Ejecutable final para el jugador.
/// </summary>
public class OlasBeaconPointTarget : TargetRules
{
	public OlasBeaconPointTarget(TargetInfo Target) : base(Target)
	{
		Type = TargetType.Game;
		DefaultBuildSettings = BuildSettingsVersion.V5;
		IncludeOrderVersion = EngineIncludeOrderVersion.Unreal5_4;

		ExtraModuleNames.Add("OlasBeaconPoint");
	}
}
