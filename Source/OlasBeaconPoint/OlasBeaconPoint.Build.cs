// Copyright Lenin 2026. Proyecto personal — Olas de Beacon Point.

using UnrealBuildTool;

/// <summary>
/// Reglas de compilacion del modulo principal del juego.
/// Aqui se declaran los modulos del engine de los que dependemos.
/// </summary>
public class OlasBeaconPoint : ModuleRules
{
	public OlasBeaconPoint(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

		// Dependencias publicas: disponibles para cualquiera que incluya nuestros headers.
		PublicDependencyModuleNames.AddRange(new string[]
		{
			"Core",
			"CoreUObject",
			"Engine",
			"InputCore",
			"EnhancedInput",   // Reservado: migracion futura. Fase 1 usa input legacy (DefaultInput.ini).
			"AIModule",        // AIPerception (deteccion de criaturas), Behavior Trees en fases futuras
			"GameplayTasks",   // Requerido por AIModule
			"UMG",             // Widgets del HUD (stamina, sanidad, objetivo)
			"Slate",
			"SlateCore"
		});

		PrivateDependencyModuleNames.AddRange(new string[]
		{
		});

		// Descomenta cuando integres audio procedural desde C++ (Fase 4-5):
		// generacion/distorsion de MetaSounds en runtime, control de submixes, etc.
		// PrivateDependencyModuleNames.AddRange(new string[] { "MetasoundEngine", "AudioMixer", "AudioExtensions" });
	}
}
