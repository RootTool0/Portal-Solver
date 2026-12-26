#include "EditorStandartElement.h"

#include "PortalSolverUtilities.h"
#include "Elements/ButtonElement.h"
#include "Elements/DoorElement.h"

FEditorStandartElement FEditorStandartElement::GetDefaultElement(FString ElementType)
{
	if(ElementType == "ADoorElement")
		return FEditorStandartElement
		(
			PortalSolverUtilities::LoadAsset<UStaticMesh>(L"/Game/SM_Door_TEST.SM_Door_TEST"),
			PortalSolverUtilities::LoadAsset<UStaticMesh>(L"/Game/Objects/Elements/Door/SM_Door_Frame.SM_Door_Frame"),
			FVector2D::ZeroVector,
			{ /* TODO */ },
			"SetState",
			ADoorElement::StaticClass()
		);
	
	if(ElementType == "AButtonElement")
		return FEditorStandartElement
		(
			PortalSolverUtilities::LoadAsset<UStaticMesh>(L"..."),
			PortalSolverUtilities::LoadAsset<UStaticMesh>(L"..."),
			FVector2D::ZeroVector,
			{ /* TODO */ },
			"GetState",
			AButtonElement::StaticClass()
		);
	
	return FEditorStandartElement
	(
		PortalSolverUtilities::LoadAsset<UStaticMesh>(L"/Game/Objects/BasicShapes/SM_Face.SM_Face"),
		nullptr,
		FVector2D::ZeroVector,
		{
			FEditorStandartElementProperty("TextureID", EEditorStandartElementPropertyType::Int8, 0)
		},
		"",
		nullptr
	);
}

TMap<FName, FString> FEditorStandartElement::GetProperties() const
{
	TMap<FName, FString> Result;
	Result.Reserve(Properties.Num());
    
	for(const auto& Property : Properties)
		Result.Emplace(Property.Name, FString::FromInt(Property.Get()));
    
	return Result;
}
