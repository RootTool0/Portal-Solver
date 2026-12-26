// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#include "Editor/Standard/Engine/StandardEditorEngineIO.h"

#include "Editor/Standard/StandardEditorStructures.h"
#include "Editor/Standard/Engine/StandardEditorEngineCore.h"

bool FStandardEditorEngineIO::Import(bool bImportHeader, bool bImportMap)
{
	TUniquePtr<FArchive> Reader(IFileManager::Get().CreateFileReader(*(FPaths::ProjectDir() / STANDARD_EDITOR_SAVES_PATH / (FStandardEditorEngineCore::FileName + ".psm"))));
	if(!Reader) return false;
	
	*Reader << FStandardEditorEngineCore::Header;
	if(bImportMap) *Reader << FStandardEditorEngineCore::Map;

	if(Reader->IsCriticalError() || Reader->GetError())
	{
		Reader->Close();
		GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Red, "Import Failed (Read Error): " + FStandardEditorEngineCore::FileName);
		return false;
	}
	
	if(!Reader->Close())
	{
		GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Red, "Import Failed (Close Error): " + FStandardEditorEngineCore::FileName);
		return false;
	}
	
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
		FileName = InName + " (" + FString::FromInt(Index) + ")";
		++Index;
	}
	
	return FileName;
}
