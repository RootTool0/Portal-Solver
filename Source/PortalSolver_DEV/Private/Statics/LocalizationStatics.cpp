// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#include "Statics/LocalizationStatics.h"

#include "Components/TextBlock.h"
#include "Settings/PortalSolverSettings.h"

void FLocalizationStatics::Initialize()
{
	LoadLocalization();
}

void FLocalizationStatics::Deinitialize()
{
	StringTable.Empty();
}

void FLocalizationStatics::LoadLocalization()
{
	// Init
	StringTable.Empty();
	
	uint8 ChoicedLanguage = static_cast<uint8>(FPortalSolverSettings::Choiced_Language);
	if(ChoicedLanguage == 0) return;
	
	// Load
	FString FilePath = FPaths::ProjectConfigDir() / L"loc_stringtable.csv";
	if (!FPaths::FileExists(FilePath))
	{
		if(GEngine) GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Red, "loc_stringtable.csv don't exists on path:" + FilePath);
		return;
	}
	
	FString ContentCSV;
	if (!FFileHelper::LoadFileToString(ContentCSV, *FilePath))
	{
		if(GEngine) GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Red, TEXT("Failed to load localization file!"));
		return;
	}

	// Parsing
	TArray<FString> Lines;
	ContentCSV.ParseIntoArrayLines(Lines);

	if(Lines.Num() == 0) return;
	
	TArray<FString> LanguageHeaders;
	Lines[0].ParseIntoArray(LanguageHeaders, L";", true);
	for(FString& LanguageHeader : LanguageHeaders) LanguageHeader = LanguageHeader.ToUpper().TrimStartAndEnd();
	Lines.RemoveAt(0);
	
	for(FString& Line : Lines)
	{
		Line = Line.TrimStartAndEnd();
		if(Line.IsEmpty() || (Line[0] == '/' && Line[1] == '/')) continue;
		
		TArray<FString> Columns;
		Line.ParseIntoArray(Columns, L";", true);
		
		if (Columns.Num() == 0) continue;
		
		StringTable.Add(Columns[0].TrimStartAndEnd().ToLower(),
			Columns.IsValidIndex(ChoicedLanguage) ? Columns[ChoicedLanguage].TrimStartAndEnd() :
			LanguageHeaders[ChoicedLanguage].ToUpper() + L" NOT TRANSLATED");
	}
	
	GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Green, TEXT("Load Localization Success!"));
}

FString FLocalizationStatics::GetLocalizedString(const FString& InKey)
{
	const FString* FoundValue = StringTable.Find(InKey.ToLower());
	return FoundValue ? *FoundValue->Replace(L"/n", L"\n") : InKey;
}

void FLocalizationStatics::ReplaceTextInTextBlock(UTextBlock* InTextBlock)
{
	if(!InTextBlock) return;
	FString LocalizedText = GetLocalizedString(InTextBlock->GetText().ToString());
	if(LocalizedText == "") return;
	InTextBlock->SetText(FText::FromString(LocalizedText));
}
