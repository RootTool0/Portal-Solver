// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#include "Editor/Standard/StandardEditorStructures.h"

#include "ImageUtils.h"
#include "PortalSolverUtilities.h"
#include "Editor/Standard/StandardEditorData.h"
#include "Editor/Standard/StandardEditorEnums.h"
#include "Editor/Standard/Engine/StandardEditorEngineData.h"

UTexture2D* FStandardEditorCoreHeader::GetThumbnail() const
{
	UTexture2D* NewTexture = UTexture2D::CreateTransient(1024, 1024, PF_B8G8R8A8);
	if (!NewTexture || !NewTexture->GetPlatformData()) return nullptr;

	FTexture2DMipMap& Mip = NewTexture->GetPlatformData()->Mips[0];
	
	void* Data = Mip.BulkData.Lock(LOCK_READ_WRITE);
	if (Data) FMemory::Memcpy(Data, Thumbnail.GetData(), Thumbnail.Num() * sizeof(FColor));
	Mip.BulkData.Unlock();
	
	NewTexture->UpdateResource();

	return NewTexture;
}

void FStandardEditorCoreHeader::SetThumbnail(UTexture2D* InTexture)
{
	if(!InTexture || !InTexture->GetPlatformData() || InTexture->GetPlatformData()->Mips.Num() == 0) return;
	
	int32 SizeX = InTexture->GetSizeX();
	int32 SizeY = InTexture->GetSizeY();
	
	TArray64<FColor> RawPixels;
	RawPixels.SetNumUninitialized(SizeX * SizeY);
	
	FTexture2DMipMap& Mip = InTexture->GetPlatformData()->Mips[0];
	if(void* Data = Mip.BulkData.Lock(LOCK_READ_ONLY)) FMemory::Memcpy(RawPixels.GetData(), Data, RawPixels.Num() * sizeof(FColor));
	Mip.BulkData.Unlock();
	
	FImageUtils::ImageResize
	(
		SizeX, SizeY, 
		RawPixels, 
		1024, 1024, 
		Thumbnail,
		false, false
	);
}

/*
UTexture2D* FStandardEditorCoreHeader::GetThumbnail() const
{
	UTexture2D* NewTexture = UTexture2D::CreateTransient(1024, 1024, PF_B8G8R8A8);
	if(!NewTexture) return nullptr;
		
	FTexture2DMipMap& Mip = NewTexture->GetPlatformData()->Mips[0]; // Error
	
	void* Data = Mip.BulkData.Lock(LOCK_READ_WRITE);
	if (Data) FMemory::Memcpy(Data, Thumbnail.GetData(), Thumbnail.Num() * sizeof(FColor));
	Mip.BulkData.Unlock();
		
	NewTexture->UpdateResource();

	return NewTexture;
}

void FStandardEditorCoreHeader::SetThumbnail(UTexture2D* InTexture)
{
	if(!InTexture) return;
	
	TArray64<FColor> RawPixels;
	InTexture->Source.GetMipData(reinterpret_cast<TArray64<uint8>&>(RawPixels), 0);
	
	FImageUtils::ImageResize
	(
		InTexture->GetSizeX(), InTexture->GetSizeY(), // Error
		RawPixels, 
		1024, 1024, 
		Thumbnail,
		false, false
	);
}
*/

void FStandardEditorCoreHeader::ResetThumbnail()
{
	SetThumbnail(PortalSolverUtilities::LoadAsset<UTexture2D>(L"/Game/UI/MainMenu/Extras/roottool.roottool"));
}

void FStandardEditorCoreElement::SetClass(EStandardEditorClass InClass)
{
	Class = InClass;
	
	const auto DataProperties = FStandardEditorEngineData::GetElementData(Class).Properties;
	for(uint8 i = 0; i < DataProperties.Num(); ++i)
		Properties[i] = DataProperties[i].DefaultValue;
}

void FStandardEditorCoreElement::VisualSetup(UStaticMeshComponent* InFront, UStaticMeshComponent* InBack, const FTransform& InFaceTransform)
{
	FaceTransform = InFaceTransform;
	if(InFront) { Front = InFront; Front->SetCollisionProfileName(L"OverlapAll"); }
	if(InBack ) { Back  = InBack;  Back ->SetCollisionProfileName(L"OverlapAll"); }
	
	VisualUpdate();
}

void FStandardEditorCoreElement::VisualUpdate()
{
	const FStandardEditorData& DataAsset = FStandardEditorEngineData::GetElementData(Class);
	CachedFrontTransform = DataAsset.FrontTransformOffset * FaceTransform;
	CachedBackTransform  = DataAsset.BackTransformOffset  * FaceTransform;
	
	if(!Front.IsValid() || !Back.IsValid()) return;
	
	Front->SetStaticMesh(DataAsset.Front.LoadSynchronous());
	Back ->SetStaticMesh(DataAsset.Back.LoadSynchronous());
	
	Front->SetWorldTransform(CachedFrontTransform);
	Back ->SetWorldTransform(CachedBackTransform );

	Back->SetMaterial(0, FStandardEditorEngineData::GetMaterial(WallMaterial));
}

void FStandardEditorCoreElement::VisualDestroy()
{
	if(Front.IsValid()) Front->DestroyComponent();
	if(Back .IsValid()) Back ->DestroyComponent();
	
	Front = nullptr;
	Back  = nullptr;
}

void FStandardEditorCoreElement::VisualUpdateVisibility(bool bNewVisibility)
{
	bCachedVisible = bNewVisibility;
	
	if(Front.IsValid()) Front->SetHiddenInGame(!bCachedVisible);
	if(Back .IsValid()) Back ->SetHiddenInGame(!bCachedVisible);
}

FStandardEditorCoreMap FStandardEditorCoreMap::GetDefault()
{
	return FStandardEditorCoreMap
	(
		FStandardEditorCoreGUID(4),
		{
			{
				FStandardEditorCoreLocation::FromIntLocation(FIntVector(0, 0, 0)),
				FStandardEditorCoreBlock
				(
					FStandardEditorCoreElement(0, EStandardEditorClass::Wall,                 EStandardEditorMaterial::Wall_Black_Small,           {}),
					FStandardEditorCoreElement(2, EStandardEditorClass::DoorElement,          EStandardEditorMaterial::Wall_White_Double,          {}),
					FStandardEditorCoreElement(3, EStandardEditorClass::DoorElement,          EStandardEditorMaterial::Wall_Black_Medium,          {}),
					FStandardEditorCoreElement(1, EStandardEditorClass::EntryElevatorElement, EStandardEditorMaterial::Wall_White_AbsoluteScience, {}),
					FStandardEditorCoreElement(0, EStandardEditorClass::Wall,                 EStandardEditorMaterial::Wall_Black_Medium,          {}),
					FStandardEditorCoreElement(4, EStandardEditorClass::ButtonElement,        EStandardEditorMaterial::Floor_White,                {})
				)
			},
			{
				FStandardEditorCoreLocation::FromIntLocation(FIntVector(1, 0, 0)),
				FStandardEditorCoreBlock
				(
					FStandardEditorCoreElement(0, EStandardEditorClass::Wall,                EStandardEditorMaterial::Wall_Black_Small,           {}),
					FStandardEditorCoreElement(0, EStandardEditorClass::Wall,                EStandardEditorMaterial::Wall_White_Double,          {}),
					FStandardEditorCoreElement(0, EStandardEditorClass::ExitElevatorElement, EStandardEditorMaterial::Wall_White_AbsoluteScience, {}),
					FStandardEditorCoreElement(0, EStandardEditorClass::Wall,                EStandardEditorMaterial::Wall_Black_Medium,          {}),
					FStandardEditorCoreElement(0, EStandardEditorClass::Wall,                EStandardEditorMaterial::Wall_Black_Medium,          {}),
					FStandardEditorCoreElement(0, EStandardEditorClass::Wall,                EStandardEditorMaterial::Floor_White,                {})
				)
			}
		},
		{}
	);
}
