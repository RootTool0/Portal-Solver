// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#pragma once

enum class ELanguage : uint32;
class UNiagaraComponent;
enum class ELevelName : uint8;
enum class EPortalSolverMesh : uint8;
enum class EPortalSolverMaterial : uint8;
enum class EPortalSolverClass : uint8;

class ABaseElement;

struct FPortalSolverUtilities
{
	static FString FormatMilliseconds(int32 Ms);
	
	static UClass* GetPortalSolverClass(EPortalSolverClass InPortalSolverClass);
	static UStaticMesh* GetPortalSolverMesh(EPortalSolverMesh InPortalSolverMesh);
	static UMaterialInterface* GetPortalSolverMaterial(EPortalSolverMaterial InPortalSolverMaterial);
	
	static void SetActorVisibility(AActor* Actor, bool bVisibility);
	static bool GetActorVisibility(AActor* Actor);
	static void SetNiagaraComponentVisibility(UNiagaraComponent* NiagaraComponent, bool bVisibility);
	
	static bool IsNeedCulling(ELevelName InLevelName);
	
	static void Save(const TCHAR* Section, const TCHAR* Name, const bool&         Value) { GConfig->SetBool  (Section, Name,  Value, GGameUserSettingsIni); }
	static void Save(const TCHAR* Section, const TCHAR* Name, const int32&        Value) { GConfig->SetInt   (Section, Name,  Value, GGameUserSettingsIni); }
	static void Save(const TCHAR* Section, const TCHAR* Name, const float&        Value) { GConfig->SetFloat (Section, Name,  Value, GGameUserSettingsIni); }
	static void Save(const TCHAR* Section, const TCHAR* Name, const FString&      Value) { GConfig->SetString(Section, Name, *Value, GGameUserSettingsIni); }
	static void Save(const TCHAR* Section, const TCHAR* Name, const FVector&      Value) { GConfig->SetVector(Section, Name,  Value, GGameUserSettingsIni); }
	static void Save(const TCHAR* Section, const TCHAR* Name, const FKey&         Value) { GConfig->SetString(Section, Name, *Value.ToString(), GGameUserSettingsIni); }
	static void Save(const TCHAR* Section, const TCHAR* Name, const FLinearColor& Value) { GConfig->SetVector(Section, Name, FVector(Value), GGameUserSettingsIni); }
	static void Save(const TCHAR* Section, const TCHAR* Name, const ELanguage&    Value) { GConfig->SetInt   (Section, Name, reinterpret_cast<const int32&>(Value), GGameUserSettingsIni); }
	
	static void Load(const TCHAR* Section, const TCHAR* Name, bool&         Value) { GConfig->GetBool  (Section, Name, Value, GGameUserSettingsIni); }
	static void Load(const TCHAR* Section, const TCHAR* Name, int32&        Value) { GConfig->GetInt   (Section, Name, Value, GGameUserSettingsIni); }
	static void Load(const TCHAR* Section, const TCHAR* Name, float&        Value) { GConfig->GetFloat (Section, Name, Value, GGameUserSettingsIni); }
	static void Load(const TCHAR* Section, const TCHAR* Name, FString&      Value) { GConfig->GetString(Section, Name, Value, GGameUserSettingsIni); }
	static void Load(const TCHAR* Section, const TCHAR* Name, FVector&      Value) { GConfig->GetVector(Section, Name, Value, GGameUserSettingsIni); }
	static void Load(const TCHAR* Section, const TCHAR* Name, FKey&         Value) { FString TempKeyName; GConfig->GetString(Section, Name, TempKeyName, GGameUserSettingsIni); Value = FKey(*TempKeyName); }
	static void Load(const TCHAR* Section, const TCHAR* Name, FLinearColor& Value) { FVector TempColorVector; if(GConfig->GetVector(Section, Name, TempColorVector, GGameUserSettingsIni)) Value = FLinearColor(TempColorVector); }
	static void Load(const TCHAR* Section, const TCHAR* Name, ELanguage&    Value) { GConfig->GetInt(Section, Name, reinterpret_cast<int32&>(Value), GGameUserSettingsIni); }
	
	static FString FormatKey(FKey Key);
	static void FormatKeysInString(FString& String);
};
