// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#pragma once

struct FAbsoluteSolverSettings
{
	
public:
	static inline float AbsoluteSolver_Translate_Scale_X = 1.153333;
	static inline float AbsoluteSolver_Translate_Scale_Y = 1;
	static inline float AbsoluteSolver_Translate_Offset_X = 0;
	static inline float AbsoluteSolver_Translate_Offset_Y = -16.2;
	
	static inline float AbsoluteSolver_Rotate_Scale_X = 1;
	static inline float AbsoluteSolver_Rotate_Scale_Y = 1;
	static inline float AbsoluteSolver_Rotate_Offset_X = 0;
	static inline float AbsoluteSolver_Rotate_Offset_Y = 0;
	
	static inline float AbsoluteSolver_Target_Scale_X = 1.153333;
	static inline float AbsoluteSolver_Target_Scale_Y = 1;
	static inline float AbsoluteSolver_Target_Offset_X = 0;
	static inline float AbsoluteSolver_Target_Offset_Y = 0;
	
	static inline FLinearColor AbsoluteSolver_Color = FLinearColor::Yellow;
	static inline bool AbsoluteSolver_IsBlack = false;
	static inline float AbsoluteSolver_Color_Alpha = 0.3;
	static inline float AbsoluteSolver_Color_Center_Emmisive = 1.5;
	static inline float AbsoluteSolver_Color_Stroke_Emmisive = 3;
	static inline float AbsoluteSolver_Rotate_Speed = 0.0025;
	static inline float AbsoluteSolver_Rotate_Speed_CW = 0;
	static inline float AbsoluteSolver_Rotate_Speed_CCW = 0;
	
	static void Load();
	static void Save();
};

// 28 лет стандартизации C++ ради того, чтобы я сам, будучи полным деменщиком, сидел и заполнял рефлексию через макросы
#define ABSOLUTE_SOLVER_SETTINGS_REFLECTION \
	X(AbsoluteSolver_Translate_Scale_X) \
	X(AbsoluteSolver_Translate_Scale_Y) \
	X(AbsoluteSolver_Translate_Offset_X) \
	X(AbsoluteSolver_Translate_Offset_Y) \
	X(AbsoluteSolver_Rotate_Scale_X) \
	X(AbsoluteSolver_Rotate_Scale_Y) \
	X(AbsoluteSolver_Rotate_Offset_X) \
	X(AbsoluteSolver_Rotate_Offset_Y) \
	X(AbsoluteSolver_Target_Scale_X) \
	X(AbsoluteSolver_Target_Scale_Y) \
	X(AbsoluteSolver_Target_Offset_X) \
	X(AbsoluteSolver_Target_Offset_Y) \
	X(AbsoluteSolver_Color) \
	X(AbsoluteSolver_IsBlack) \
	X(AbsoluteSolver_Color_Alpha) \
	X(AbsoluteSolver_Color_Center_Emmisive) \
	X(AbsoluteSolver_Color_Stroke_Emmisive) \
	X(AbsoluteSolver_Rotate_Speed) \
	X(AbsoluteSolver_Rotate_Speed_CW) \
	X(AbsoluteSolver_Rotate_Speed_CCW) \
