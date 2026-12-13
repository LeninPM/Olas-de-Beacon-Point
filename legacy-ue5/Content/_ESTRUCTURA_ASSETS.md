# Content/ — estructura de assets (crear en el editor)

Esta carpeta la gestiona el UE5 Editor (archivos `.uasset`/`.umap` binarios).
El codigo C++ ya referencia esta organizacion; crea las carpetas al abrir el editor:

```
Content/
├── Maps/
│   └── L_BeaconPoint_Greybox      (nivel de prueba de Fase 1)
├── Blueprints/
│   ├── Player/BP_OlasPlayer       (hereda de AOlasPlayerCharacter)
│   ├── Creatures/BP_LongHorse      (hereda de ACreature_LongHorse)
│   ├── Core/BP_OlasGameMode        (hereda de AOlasGameMode)
│   └── World/BP_Checkpoint         (hereda de AOlasCheckpoint)
├── Input/
│   ├── IMC_Default                 (InputMappingContext)
│   └── Actions/ IA_Move, IA_Look, IA_Jump, IA_Sprint, IA_Crouch, IA_Interact, IA_HoldBreath
├── Data/
│   └── DA_Waves                    (UOlasWaveDataAsset con las olas 0-4)
├── UI/
│   └── WBP_HUD                     (stamina, sanidad, objetivo)
├── Audio/                          (SFX + MetaSounds — ver README, seccion audio)
├── Models/                         (mallas de criaturas — placeholders al inicio)
└── Environments/                   (Beacon Point)
```

> No versionamos `Content/` vacio; este `.md` sirve de guia y de `.gitkeep`.
