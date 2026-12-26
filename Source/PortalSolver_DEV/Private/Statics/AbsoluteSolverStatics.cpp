// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#include "Statics/AbsoluteSolverStatics.h"

#include "ImageUtils.h"
#include "PortalSolverTemplates.h"
#include "Materials/MaterialParameterCollectionInstance.h"
#include "Materials/MaterialParameterCollection.h"
#include "Settings/AbsoluteSolverSettings.h"
#include "Kismet/KismetRenderingLibrary.h"
#include "Engine/Canvas.h"
#include "GameCore/PortalSolver.h"

/*
void DrawTextureToRenderTarget(UObject* WorldContextObject, UTexture2D* Source, UTextureRenderTarget2D* Target)
{
	if (!Source || !Target) return;
	
	Source->UpdateResource();

	FlushRenderingCommands();
	
	FTextureResource* SourceResource = Source->GetResource();
	FTextureRenderTargetResource* RTResource = Target->GameThread_GetRenderTargetResource();
	
	/*
	if (!SourceResource || !RTResource)
	{
		GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Red, "R Not Ready!");
		return;
	}
	#1#
	
	// FTextureRenderTargetResource* RTResource = Target->GameThread_GetRenderTargetResource();
	// if(!RTResource) return;
	
	UWorld* World = WorldContextObject->GetWorld();
	
	FCanvas Canvas(RTResource, nullptr, World, World->Scene ? World->Scene->GetFeatureLevel() : GMaxRHIFeatureLevel);
	FCanvasTileItem TileItem(FVector2D(0, 0), Source->GetResource(), FVector2D(Target->SizeX, Target->SizeY), FLinearColor::White);
	TileItem.BlendMode = SE_BLEND_Opaque;
	
	Canvas.DrawItem(TileItem);
	Canvas.Flush_GameThread();
    
	Target->UpdateResourceImmediate(false);
}
*/

void DrawTextureToRenderTarget(UTexture2D* InSource, UTextureRenderTarget2D* OutTarget)
{
	if(!InSource || !OutTarget) return;
	
	InSource->UpdateResource();
	
	UCanvas* Canvas;
	FVector2D Size;
	FDrawToRenderTargetContext Context;
	UKismetRenderingLibrary::BeginDrawCanvasToRenderTarget(GPortalSolver, OutTarget, Canvas, Size, Context);
	if(Canvas) Canvas->K2_DrawTexture(InSource, FVector2D::ZeroVector, Size, FVector2D::ZeroVector, FVector2D::UnitVector, FLinearColor::White, EBlendMode::BLEND_Opaque);
	UKismetRenderingLibrary::EndDrawCanvasToRenderTarget(GPortalSolver, Context);
	
	OutTarget->UpdateResourceImmediate(false);
}

void LoadAndDrawAbsoluteSolverTexture(const FString& InTextureName, UTexture2D* InDefaultTexture, UTextureRenderTarget2D* OutRenderTarget)
{
	if(!OutRenderTarget) return;
	
	FString CustomTexturePath = FPaths::ProjectConfigDir() / "Absolute Solver" / (InTextureName + ".png");
	UTexture2D* CustomTexture = nullptr;
	if(FPaths::FileExists(CustomTexturePath)) CustomTexture = FImageUtils::ImportFileAsTexture2D(CustomTexturePath);
	
	DrawTextureToRenderTarget(CustomTexture ? CustomTexture : InDefaultTexture, OutRenderTarget);
}

void FAbsoluteSolverStatics::Initialize(UObject* WorldContextObject)
{
	AbsoluteSolverCollection = FSoftObjectPath(L"/Game/VFX/AbsoluteSolver/MPC_AbsoluteSolver.MPC_AbsoluteSolver");
	CallbackPingCollection   = FSoftObjectPath(L"/Game/VFX/CallbackPing/MPC_CallbackPing.MPC_CallbackPing");
	
	GPortalSolver->GetWorld()->GetTimerManager().SetTimerForNextTick([]()
	{
		UTexture2D* T_AS_Translate       = PortalSolverTemplates::LoadAsset<UTexture2D>(L"/Game/VFX/AbsoluteSolver/Textures/T_AS_Translate.T_AS_Translate");
		UTexture2D* T_AS_Rotation_Static = PortalSolverTemplates::LoadAsset<UTexture2D>(L"/Game/VFX/AbsoluteSolver/Textures/T_AS_Rotation_Static.T_AS_Rotation_Static");
		UTexture2D* T_AS_Rotation_CW     = PortalSolverTemplates::LoadAsset<UTexture2D>(L"/Game/VFX/AbsoluteSolver/Textures/T_AS_Rotation_CW.T_AS_Rotation_CW");
		UTexture2D* T_AS_Rotation_CCW    = PortalSolverTemplates::LoadAsset<UTexture2D>(L"/Game/VFX/AbsoluteSolver/Textures/T_AS_Rotation_CCW.T_AS_Rotation_CCW");
		UTexture2D* T_AS_Target          = PortalSolverTemplates::LoadAsset<UTexture2D>(L"/Game/VFX/AbsoluteSolver/Textures/T_AS_Target.T_AS_Target");
		UTexture2D* T_AS_Target_Rotating = PortalSolverTemplates::LoadAsset<UTexture2D>(L"/Game/VFX/AbsoluteSolver/Textures/T_AS_Target_Rotating.T_AS_Target_Rotating");
		
		UTextureRenderTarget2D* T_RT_AS_Translate       = PortalSolverTemplates::LoadAsset<UTextureRenderTarget2D>(L"/Game/VFX/AbsoluteSolver/RenderTargets/T_RT_AS_Translate.T_RT_AS_Translate");
		UTextureRenderTarget2D* T_RT_AS_Rotation_Static = PortalSolverTemplates::LoadAsset<UTextureRenderTarget2D>(L"/Game/VFX/AbsoluteSolver/RenderTargets/T_RT_AS_Rotation_Static.T_RT_AS_Rotation_Static");
		UTextureRenderTarget2D* T_RT_AS_Rotation_CW     = PortalSolverTemplates::LoadAsset<UTextureRenderTarget2D>(L"/Game/VFX/AbsoluteSolver/RenderTargets/T_RT_AS_Rotation_CW.T_RT_AS_Rotation_CW");
		UTextureRenderTarget2D* T_RT_AS_Rotation_CCW    = PortalSolverTemplates::LoadAsset<UTextureRenderTarget2D>(L"/Game/VFX/AbsoluteSolver/RenderTargets/T_RT_AS_Rotation_CCW.T_RT_AS_Rotation_CCW");
		UTextureRenderTarget2D* T_RT_AS_Target          = PortalSolverTemplates::LoadAsset<UTextureRenderTarget2D>(L"/Game/VFX/AbsoluteSolver/RenderTargets/T_RT_AS_Target.T_RT_AS_Target");
		UTextureRenderTarget2D* T_RT_AS_Target_Rotating = PortalSolverTemplates::LoadAsset<UTextureRenderTarget2D>(L"/Game/VFX/AbsoluteSolver/RenderTargets/T_RT_AS_Target_Rotating.T_RT_AS_Target_Rotating");
		
		LoadAndDrawAbsoluteSolverTexture("T_AS_Translate",       T_AS_Translate,       T_RT_AS_Translate);
		LoadAndDrawAbsoluteSolverTexture("T_AS_Rotation_Static", T_AS_Rotation_Static, T_RT_AS_Rotation_Static);
		LoadAndDrawAbsoluteSolverTexture("T_AS_Rotation_CW",     T_AS_Rotation_CW,     T_RT_AS_Rotation_CW);
		LoadAndDrawAbsoluteSolverTexture("T_AS_Rotation_CCW",    T_AS_Rotation_CCW,    T_RT_AS_Rotation_CCW);
		LoadAndDrawAbsoluteSolverTexture("T_AS_Target",          T_AS_Target,          T_RT_AS_Target);
		LoadAndDrawAbsoluteSolverTexture("T_AS_Target_Rotating", T_AS_Target_Rotating, T_RT_AS_Target_Rotating);
	});
	
	//GEngine->AddOnScreenDebugMessage(-1, 5, FAbsoluteSolverSettings::AbsoluteSolver_Color.ToFColor(false), FString::Printf(L"Absolute Solver Subsystem: AbsoluteSolver_Color = %s", *FAbsoluteSolverSettings::AbsoluteSolver_Color.ToString()));
}

void FAbsoluteSolverStatics::InitializeToWorld()
{
	CallbackPingCollectionInstance   = GPortalSolver->GetWorld()->GetParameterCollectionInstance(AbsoluteSolverCollection.LoadSynchronous());
	AbsoluteSolverCollectionInstance = GPortalSolver->GetWorld()->GetParameterCollectionInstance(CallbackPingCollection.LoadSynchronous());
	Update(false);
}

void FAbsoluteSolverStatics::Update(bool bOnlyColor)
{
	if(!CallbackPingCollectionInstance.IsValid())
	{
		GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Red, L"Absolute Solver Subsystem: MPCI_AbsoluteSolver error");
		return;
	}
	
	CallbackPingCollectionInstance->SetVectorParameterValue(L"AS_Color", FAbsoluteSolverSettings::AbsoluteSolver_Color);
	CallbackPingCollectionInstance->SetScalarParameterValue(L"AS_Color_IsWhite", FAbsoluteSolverSettings::AbsoluteSolver_IsBlack ? 0.f : 1.f);
	if(bOnlyColor) return;
	
	CallbackPingCollectionInstance->SetVectorParameterValue(L"AS_Translate_ScaleOffset", FVector4
	(
		FAbsoluteSolverSettings::AbsoluteSolver_Translate_Scale_X - 1,
		FAbsoluteSolverSettings::AbsoluteSolver_Translate_Scale_Y - 1,
		FAbsoluteSolverSettings::AbsoluteSolver_Translate_Offset_X,
		FAbsoluteSolverSettings::AbsoluteSolver_Translate_Offset_Y
	));
	
	CallbackPingCollectionInstance->SetVectorParameterValue(L"AS_Rotate_ScaleOffset", FVector4
	(
		FAbsoluteSolverSettings::AbsoluteSolver_Rotate_Scale_X - 1,
		FAbsoluteSolverSettings::AbsoluteSolver_Rotate_Scale_Y - 1,
		FAbsoluteSolverSettings::AbsoluteSolver_Rotate_Offset_X,
		FAbsoluteSolverSettings::AbsoluteSolver_Rotate_Offset_Y
	));
	
	CallbackPingCollectionInstance->SetScalarParameterValue(L"AS_Color_Alpha", FAbsoluteSolverSettings::AbsoluteSolver_Color_Alpha);
	CallbackPingCollectionInstance->SetScalarParameterValue(L"AS_Color_Center_Emmisive", FAbsoluteSolverSettings::AbsoluteSolver_Color_Center_Emmisive);
	CallbackPingCollectionInstance->SetScalarParameterValue(L"AS_Color_Stroke_Emmisive", FAbsoluteSolverSettings::AbsoluteSolver_Color_Stroke_Emmisive);
	CallbackPingCollectionInstance->SetScalarParameterValue(L"AS_Rotate_Speed", FAbsoluteSolverSettings::AbsoluteSolver_Rotate_Speed);
	CallbackPingCollectionInstance->SetScalarParameterValue(L"AS_Rotate_Speed_CW", FAbsoluteSolverSettings::AbsoluteSolver_Rotate_Speed_CW);
	CallbackPingCollectionInstance->SetScalarParameterValue(L"AS_Rotate_Speed_CCW", FAbsoluteSolverSettings::AbsoluteSolver_Rotate_Speed_CCW);
}

void FAbsoluteSolverStatics::UpdateRotating(float AddAngle)
{
	if(auto* CallbackPingCollectionInstancePtr = CallbackPingCollectionInstance.Get())
		CallbackPingCollectionInstancePtr->SetScalarParameterValue(L"AS_Rotate_Angle", CurrentRotatingAngle += AddAngle);
}

void FAbsoluteSolverStatics::CallCallbackPing(float Duration)
{
	if(auto* AbsoluteSolverCollectionInstancePtr = AbsoluteSolverCollectionInstance.Get())
	{
		AbsoluteSolverCollectionInstancePtr->SetScalarParameterValue(FName("StartTime"), GPortalSolver->GetWorld()->GetTimeSeconds());
		AbsoluteSolverCollectionInstancePtr->SetScalarParameterValue(FName("Duration"), Duration);
	}
}
