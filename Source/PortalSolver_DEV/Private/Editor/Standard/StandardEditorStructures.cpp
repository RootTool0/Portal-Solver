// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#include "Editor/Standard/StandardEditorStructures.h"

#include "Editor/Standard/StandardEditorDefaultThumbnail.h"

UTexture2D* FStandardEditorHeader::GetThumbnail() const
{
	UTexture2D* NewTexture = UTexture2D::CreateTransient(STANDARD_EDITOR_DEFAULT_THUMBNAIL_WIDTH, STANDARD_EDITOR_DEFAULT_THUMBNAIL_HEIGHT, PF_B8G8R8A8);
	if (!NewTexture || !NewTexture->GetPlatformData()) return nullptr;

	FTexture2DMipMap& Mip = NewTexture->GetPlatformData()->Mips[0];
	
	void* Data = Mip.BulkData.Lock(LOCK_READ_WRITE);
	if (Data) FMemory::Memcpy(Data, Thumbnail.GetData(), Thumbnail.Num() * sizeof(FColor));
	Mip.BulkData.Unlock();
	
	NewTexture->UpdateResource();

	return NewTexture;
}

void FStandardEditorHeader::ResetThumbnail(const bool bUploadDefaul)
{
	Thumbnail.SetNumUninitialized(STANDARD_EDITOR_DEFAULT_THUMBNAIL_WIDTH * STANDARD_EDITOR_DEFAULT_THUMBNAIL_HEIGHT);
	if(bUploadDefaul) FMemory::Memcpy(Thumbnail.GetData(), StandardEditorDefaultThumbnailData, STANDARD_EDITOR_DEFAULT_THUMBNAIL_WIDTH * STANDARD_EDITOR_DEFAULT_THUMBNAIL_HEIGHT * sizeof(FColor));
}

FStandardEditorMap FStandardEditorMap::GetDefault()
{
	return FStandardEditorMap
	(
		FStandardEditorGUID(2),
		FStandardEditorStaticMap
		(
			{
				{ FStandardEditorLocation( 200,  200,   0), FStandardEditorStaticBlock() },
				{ FStandardEditorLocation( 200,    0,   0), FStandardEditorStaticBlock() },
				{ FStandardEditorLocation( 200, -200,   0), FStandardEditorStaticBlock() },
				
				{ FStandardEditorLocation(   0,  200,   0), FStandardEditorStaticBlock() },
				{ FStandardEditorLocation(   0,    0,   0), FStandardEditorStaticBlock() },
				{ FStandardEditorLocation(   0, -200,   0), FStandardEditorStaticBlock() },
				
				{ FStandardEditorLocation(-200,  200,   0), FStandardEditorStaticBlock() },
				{ FStandardEditorLocation(-200,    0,   0), FStandardEditorStaticBlock() },
				{ FStandardEditorLocation(-200, -200,   0), FStandardEditorStaticBlock() },
				
				{ FStandardEditorLocation( 200,  200, 200), FStandardEditorStaticBlock() },
				{ FStandardEditorLocation( 200,    0, 200), FStandardEditorStaticBlock() },
				{ FStandardEditorLocation( 200, -200, 200), FStandardEditorStaticBlock() },
				
				{ FStandardEditorLocation(   0,  200, 200), FStandardEditorStaticBlock() },
				{ FStandardEditorLocation(   0,    0, 200), FStandardEditorStaticBlock() },
				{ FStandardEditorLocation(   0, -200, 200), FStandardEditorStaticBlock() },
				
				{ FStandardEditorLocation(-200,  200, 200), FStandardEditorStaticBlock() },
				{ FStandardEditorLocation(-200,    0, 200), FStandardEditorStaticBlock() },
				{ FStandardEditorLocation(-200, -200, 200), FStandardEditorStaticBlock() },
			}
		),
		FStandardEditorElementMap
		(
			{
				{ 0, { EPortalSolverClass::EntryElevatorElement, FStandardEditorLocation( 200, 0, 0), EStandardEditorAxis::PositiveX, 0, 0, { 0, 16770976, 10551295 } } },
				{ 1, { EPortalSolverClass::ExitElevatorElement , FStandardEditorLocation(-200, 0, 0), EStandardEditorAxis::NegativeX, 0, 0, { 1, 16770976, 10551295 } } }
			}
		),
		{}
	);
}
