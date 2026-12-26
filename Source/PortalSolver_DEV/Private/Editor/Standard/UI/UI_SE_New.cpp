// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#include "Editor/Standard/UI/UI_SE_New.h"

#include "DesktopPlatformModule.h"
#include "IDesktopPlatform.h"
#include "IImageWrapper.h"
#include "IImageWrapperModule.h"
#include "ImageUtils.h"
#include "Components/EditableText.h"
#include "Components/Image.h"
#include "Editor/Standard/Engine/StandardEditorEngineCore.h"
#include "Editor/Standard/Engine/StandardEditorEngineIO.h"
#include "Editor/Standard/StandardEditorDefaultThumbnail.h"
#include "Editor/Standard/UI/UI_SE_Main.h"
#include "Statics/UserInterfaceStatics.h"
#include "UMG/UMG_PS_Small_Button.h"

void UUI_SE_New::NativeConstruct()
{
	Super::NativeConstruct();

	if(B_Create) B_Create->OnClicked.AddDynamic(this, &UUI_SE_New::Create_Button_Click);
	if(B_LoadThumbnail) B_LoadThumbnail->OnClicked.AddDynamic(this, &UUI_SE_New::LoadThumbnail_Button_Click);
	if(MTB_Name) MTB_Name->OnTextChanged.AddDynamic(this, &UUI_SE_New::Name_Text_Changed);
    
    UI_SE_Main = FUserInterfaceStatics::GetMenuFromBottom<UUI_SE_Main>(1);
    MTB_Name->SetText(FText::FromString(UI_SE_Main->CachedHeader.Name));
    MTB_Description->SetText(FText::FromString(UI_SE_Main->CachedHeader.Description));
    TB_Author->SetText(FText::FromString(UI_SE_Main->CachedHeader.Author));
    
    UpdateThumbnail();
    UpdateFileName();
}

void UUI_SE_New::Create_Button_Click()
{
    if(MTB_Name->GetText().IsEmptyOrWhitespace()) { GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Red, "Name is empty!"); return; }
    if(TB_Author->GetText().IsEmptyOrWhitespace()) { GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Red, "Author is empty!"); return; }
    
    UpdateCache();
    
    FStandardEditorEngineCore::FileName = UI_SE_Main->CachedFileName;
    FStandardEditorEngineCore::Header = UI_SE_Main->CachedHeader;
    FStandardEditorEngineCore::Map = FStandardEditorMap::GetDefault();
    
    FStandardEditorEngineIO::Export();
    FStandardEditorEngineCore::TravelToStandardEditor();
}

void UUI_SE_New::LoadThumbnail_Button_Click()
{
    IDesktopPlatform* DesktopPlatform = FDesktopPlatformModule::Get();
    if (!DesktopPlatform) return;
    
    TArray<FString> SelectedFiles;
    if(!DesktopPlatform->OpenFileDialog(
        nullptr, TEXT("Choose Thumbnail Image"), TEXT(""), TEXT(""), 
        TEXT("Image files (*.png;*.jpg;*.jpeg)|*.png;*.jpg;*.jpeg"), 
        EFileDialogFlags::None, SelectedFiles) || SelectedFiles.IsEmpty()) return;
    
    FString FilePath = SelectedFiles[0];
    TArray<uint8> RawFileData;
    if(!FFileHelper::LoadFileToArray(RawFileData, *FilePath)) return;
    
    IImageWrapperModule& ImageWrapperModule = FModuleManager::LoadModuleChecked<IImageWrapperModule>(FName("ImageWrapper"));
    TSharedPtr<IImageWrapper> ImageWrapper = ImageWrapperModule.CreateImageWrapper(ImageWrapperModule.DetectImageFormat(RawFileData.GetData(), RawFileData.Num()));
    if(!ImageWrapper.IsValid() || !ImageWrapper->SetCompressed(RawFileData.GetData(), RawFileData.Num())) return;
    
    TArray<uint8> UncompressedBGRA;
    if(!ImageWrapper->GetRaw(ERGBFormat::BGRA, 8, UncompressedBGRA)) return;
    
    TArray<FColor> SrcColors;
    SrcColors.SetNumUninitialized(ImageWrapper->GetWidth() * ImageWrapper->GetHeight());
    FMemory::Memcpy(SrcColors.GetData(), UncompressedBGRA.GetData(), UncompressedBGRA.Num());
    
    FImageUtils::ImageResize
    (
        ImageWrapper->GetWidth(), ImageWrapper->GetHeight(), 
        SrcColors, 
        STANDARD_EDITOR_DEFAULT_THUMBNAIL_WIDTH, STANDARD_EDITOR_DEFAULT_THUMBNAIL_HEIGHT, 
        UI_SE_Main->CachedHeader.Thumbnail, 
        false, false
    );
    
    UpdateThumbnail();
}

void UUI_SE_New::Name_Text_Changed(const FText& Text)
{
    UI_SE_Main->CachedFileName = FStandardEditorEngineIO::NameToFileName(Text.ToString());
    UpdateFileName();
}

void UUI_SE_New::UpdateThumbnail()
{
    I_Thumbnail->SetBrushFromTexture(UI_SE_Main->CachedHeader.GetThumbnail());
}

void UUI_SE_New::UpdateFileName()
{
    ET_FileName->SetText(FText::FromString("\"" + (UI_SE_Main->CachedFileName == "" ? "chamber" : UI_SE_Main->CachedFileName) + ".psm\""));
}

void UUI_SE_New::UpdateCache()
{
    UI_SE_Main->CachedHeader.Name = MTB_Name->GetText().ToString();
    UI_SE_Main->CachedHeader.Description = MTB_Description->GetText().ToString();
    UI_SE_Main->CachedHeader.Author = TB_Author->GetText().ToString();
}
