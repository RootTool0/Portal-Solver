// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#pragma once

class ASingleplayerCharacter;

struct FSolverGunSpringArmStatics
{
	
public:
	#define SOLVER_GUN_SPRING_ARM_STATICS_RADIUS                  20.f
	#define SOLVER_GUN_SPRING_ARM_STATICS_CENTER_POINT_DISTANCE   600.f
	#define SOLVER_GUN_SPRING_ARM_STATICS_LIMIT_TO_START_ROTATING 10.f
	
	#define SOLVER_GUN_SPRING_ARM_STATICS_INTERP_SPEED     6.0f
	#define SOLVER_GUN_SPRING_ARM_STATICS_HORIZONTAL_SPEED 5.5f
	#define SOLVER_GUN_SPRING_ARM_STATICS_VERTICAL_SPEED   1.5f
	
	#define SOLVER_GUN_SPRING_ARM_STATICS_CLAMP_HORIZONTAL_MIN -15.f
	#define SOLVER_GUN_SPRING_ARM_STATICS_CLAMP_HORIZONTAL_MAX 15.f
	#define SOLVER_GUN_SPRING_ARM_STATICS_CLAMP_VERTICAL_MIN   -90.f
	#define SOLVER_GUN_SPRING_ARM_STATICS_CLAMP_VERTICAL_MAX   90.f
	
	#define SOLVER_GUN_SPRING_ARM_STATICS_WALK_FREQ     6.f
	#define SOLVER_GUN_SPRING_ARM_STATICS_WALK_POS_AMPL 0.001f
	#define SOLVER_GUN_SPRING_ARM_STATICS_WALK_ROT_AMPL 0.025f
	
	#define SOLVER_GUN_SPRING_ARM_STATICS_CLAMP_ENABLED 1
	
	static void Initialize(ASingleplayerCharacter* InSingleplayerCharacter);
	static void Tick(ASingleplayerCharacter* InSingleplayerCharacter, float DeltaTime);

private:
	static inline FRotator OldCameraRotation = FRotator::ZeroRotator;
	static inline FVector SolverGunDefaultPosition = FVector::ZeroVector;
	static inline FVector SolverGunImAxis = FVector::ZeroVector;
	
	static inline FVector SolverGunCurrentPosition = FVector::ZeroVector;
	static inline float SolverGunAngle = 0;
};
