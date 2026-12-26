// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#pragma once

UENUM()
enum class ELaserColorEditor : uint8
{
	Red   = 0b100 UMETA(DisplayName = "Red"),
	Green = 0b010 UMETA(DisplayName = "Green"),
	Blue  = 0b001 UMETA(DisplayName = "Blue"),
	
	Yellow = 0b110 UMETA(DisplayName = "Yellow"),
	Purple = 0b101 UMETA(DisplayName = "Purple"),
	Cyan   = 0b011 UMETA(DisplayName = "Cyan"),
	
	White  = 0b111 UMETA(DisplayName = "White"),
	Black  = 0b000
};
ENUM_CLASS_FLAGS(ELaserColorEditor);

enum class ELaserColor : uint32
{
	Red    = 0x00FF0000,
	Green  = 0x0000FF00,
	Blue   = 0x000000FF,
	
	Yellow = Red | Green,
	Purple = Red | Blue,
	Cyan   = Green | Blue,
	
	White  = Red | Green | Blue,
	Black  = 0
};
ENUM_CLASS_FLAGS(ELaserColor);

enum class ELanguage : uint32
{
	None        = 0,
	Russian     = 1,
	English     = 2,
//	German      = 3,
//	Belorussian = 4,
//	Spanish     = 5,
//	Ukrainian   = 6
};

enum class ELevelName : uint8
{
//	Tutorial = 0,
	Beta1    = 1,
	Beta2    = 2,
	Beta3    = 3,
	Beta4    = 4,
//	Beta5    = 5,
//	Beta6    = 6,
	Count,
	
	MainMenu,
	
	NagatoWorld,
	PseWorld,
	StandardEditor
};

enum class ELevelType : uint8
{
	None = 0,
	
	MainMenu       = 1 << 0,
	Game           = 1 << 1,
	
	StandardEditor = 1 << 2,
	Pse            = 1 << 3,
    
	Speedrun = 1 << 7,
	End      = 1 << 6
};

ENUM_CLASS_FLAGS(ELevelType);

enum class EPortalSolverMesh : uint8
{
	Plane               = 0x00,
	Face                = 0x01,
	Cube                = 0x02,
	
	Cup_Inner           = 0x03,
	Cup_Outer           = 0x04,
	II_Inner            = 0x05,
	II_Outer            = 0x06,
	O_Inner             = 0x07,
	O_Outer             = 0x08,
	U_Inner             = 0x09,
	U_Outer             = 0x0A,
	
	Door_Frame          = 0x0B,
	Laser_Frame         = 0x0C,
	Laser_Frame_Shifted = 0x0D,
	Plane_Z_Shifted     = 0x0E,
	Cube_Dropper_Frame  = 0x0F,
	
	Count
};

enum class EPortalSolverMaterial : uint8
{
	Wall_White_Small           = 0x00,
	Wall_White_Medium          = 0x01,
	Wall_White_Double          = 0x02,
	Wall_White_Big             = 0x03,
	Wall_White_AbsoluteScience = 0x04,
	
	Wall_Black_Small           = 0x05,
	Wall_Black_Medium          = 0x06,
	Wall_Black_Big             = 0x07,
	
	Floor_White                = 0x08,
	Floor_Black                = 0x09,
	
	Window_Metal_Grid          = 0x0A,
	Window_Glass_Metal_Grid    = 0x0B,
	
	Wall_Yellow_1_0            = 0x0C,
	Wall_Yellow_1_5            = 0x0D,
	
	Count
};

enum class EPortalSolverClass : uint8
{
	EntryElevatorElement          = 0x00,
	ExitElevatorElement           = 0x01,
	
	DoorElement                   = 0x02,
	ButtonElement                 = 0x03,
	AntiExpropriationFieldElement = 0x04,
	PedestalButtonElement         = 0x05,
	SolverButtonElement           = 0x06,
	IndicatorElement              = 0x07,
	
	LaserTxElement                = 0x08,
	LaserRxElement                = 0x09,
	LaserRelayElement             = 0x0A,
	LaserPanelElement             = 0x0B,
	
	LaserCubeElement              = 0x0C,
	WeightCubeElement             = 0x0D,
	
	FaithPlateElement             = 0x0E,
	PanelElement                  = 0x0F,
	StairsElement                 = 0x10,
	CubeDropperElement            = 0x11,
	SolverGunPedestalElement      = 0x12,
	FlashlightElement             = 0x13,
	WindowElement                 = 0x14,
	
	TriggerElement                = 0x15,
	LampElement                   = 0x16,
	
	Count
};

UENUM()
enum class EColorThemeTarget : uint8
{
	None       UMETA(DisplayName = "None"),
	Background UMETA(DisplayName = "Background"),
	Foreground UMETA(DisplayName = "Foreground")
};
