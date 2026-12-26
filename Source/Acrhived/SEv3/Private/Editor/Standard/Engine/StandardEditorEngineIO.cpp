#include "Editor/Standard/Engine/StandardEditorEngineIO.h"

#include "Editor/Standard/StandardEditorStructures.h"
#include "Editor/Standard/Engine/StandardEditorEngineCore.h"

// Гарантировать, что 0-м обьектом буде именно ВЫХОДНОЙ ЛИФТ
// Возможно расширить, что 1-м обьектом будет ВХОДНОЙ ЛИФТ, но оставлю как идею
bool CheckExitElevatorCheckSum()
{
	for(const auto [_, __, ___, Element] : FStandardEditorEngineCore::Map)
		if(Element.Class == EStandardEditorClass::ExitElevatorElement && Element.GUID.Data == 0)
			return true;
	return false;
}

/*
bool FStandardEditorEngineIO::Import(const FString& InFileName, FStandardEditorCoreHeader& OutStandardEditorCoreHeader, FStandardEditorCoreMap& OutStandardEditorCoreMap)
{
	TUniquePtr<FArchive> Reader(IFileManager::Get().CreateFileReader(*(FPaths::ProjectDir() / STANDARD_EDITOR_SAVES_PATH / (InFileName + ".psm"))));
	if(!Reader) return false;
	
	*Reader << OutStandardEditorCoreHeader;
	*Reader << OutStandardEditorCoreMap;
	Reader->Close();
	
	if(!CheckExitElevatorCheckSum(OutStandardEditorCoreMap))
		GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Red, "[FStandardEditorEngineIO] Check ExitElevator CheckSum - ERROR!");
	
	GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Green, "Import Success: " + InFileName);
	return true;
}

bool FStandardEditorEngineIO::Export(const FString& InFileName, const FStandardEditorCoreHeader& InStandardEditorCoreHeader, const FStandardEditorCoreMap& InStandardEditorCoreMap)
{
	TUniquePtr<FArchive> Writer(IFileManager::Get().CreateFileWriter(*(FPaths::ProjectDir() / STANDARD_EDITOR_SAVES_PATH / (InFileName + ".psm"))));
	if(!Writer) return false;

	*Writer << InStandardEditorCoreHeader;
	*Writer << InStandardEditorCoreMap;
	Writer->Close();
	
	GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Green, "Export Success: " + InFileName);
	return true;
}

void FStandardEditorEngineIO::ImportOnlyHeader(const FString& InFileName, FStandardEditorCoreHeader& OutStandardEditorCoreHeader)
{
	TUniquePtr<FArchive> Reader(IFileManager::Get().CreateFileReader(*(FPaths::ProjectDir() / STANDARD_EDITOR_SAVES_PATH / (InFileName + ".psm"))));
	if(!Reader) return;
	
	*Reader << OutStandardEditorCoreHeader;
	Reader->Close();
}
*/

bool FStandardEditorEngineIO::Import(bool bImportHeader, bool bImportMap)
{
	TUniquePtr<FArchive> Reader(IFileManager::Get().CreateFileReader(*(FPaths::ProjectDir() / STANDARD_EDITOR_SAVES_PATH / (FStandardEditorEngineCore::FileName + ".psm"))));
	if(!Reader) return false;
	
	*Reader << FStandardEditorEngineCore::Header;
	if(bImportMap) *Reader << FStandardEditorEngineCore::Map;
	Reader->Close();
	
	if(bImportMap && !CheckExitElevatorCheckSum())
		GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Red, "[FStandardEditorEngineIO] Check ExitElevator CheckSum - ERROR!");
	
	GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Green, "Import Success: " + FStandardEditorEngineCore::FileName);
	return true;
}

bool FStandardEditorEngineIO::Export()
{
	if(FStandardEditorEngineCore::Header.Description == "") FStandardEditorEngineCore::Header.Description = "No description provided.";
	GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Green, "Header: " + FStandardEditorEngineCore::Header.ToString());
	
	TUniquePtr<FArchive> Writer(IFileManager::Get().CreateFileWriter(*(FPaths::ProjectDir() / STANDARD_EDITOR_SAVES_PATH / (FStandardEditorEngineCore::FileName + ".psm"))));
	if(!Writer) return false;
	
	*Writer << FStandardEditorEngineCore::Header;
	*Writer << FStandardEditorEngineCore::Map;
	Writer->Close();
	
	GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Green, "Export Success: " + FStandardEditorEngineCore::FileName);
	return true;
}

void FStandardEditorEngineIO::GetFileNames(TArray<FString>& OutFileNames)
{
	IFileManager::Get().FindFiles(OutFileNames, *(FPaths::ProjectDir() / STANDARD_EDITOR_SAVES_PATH / "*.psm"), true, false);
	for(FString& OutFileName : OutFileNames) OutFileName = FPaths::GetBaseFilename(OutFileName); 
}

bool FStandardEditorEngineIO::CheckFileNameExists(const FString& InFileName)
{
	return IFileManager::Get().FileExists(*(FPaths::ProjectDir() / STANDARD_EDITOR_SAVES_PATH / (InFileName + ".psm")));
}

FString FStandardEditorEngineIO::NameToFileName(const FString& InName)
{
	int32 Index = 1;
	FString FileName = InName;
	while(FStandardEditorEngineIO::CheckFileNameExists(FileName))
	{
		FileName = InName + " (" + FString::FromInt(Index) + ")"; // FString::Printf("%s (%d)")
		++Index;
	}
	
	return FileName;
}
