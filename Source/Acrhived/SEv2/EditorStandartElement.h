#pragma once

struct FEditorStandartFace;

enum class EEditorStandartElementPropertyType : uint8_t
{
	Bool,
	Int8
};

struct FEditorStandartElementProperty;
struct FEditorStandartElement;


struct FEditorStandartElement
{
public:
	UStaticMesh* Front;
	UStaticMesh* Back;
	FVector2D LocalPosition;
	TArray<FEditorStandartElementProperty> Properties;

	FString DefaultPin;
	UClass* ElementClass;
	// If ElementClass == nullptr => This is Static Mesh (FNagatoStaticMeshs)
	// Else => Element

	static FEditorStandartElement GetDefaultElement(FString ElementType);
	TMap<FName, FString> GetProperties() const;
};

struct FEditorStandartElementProperty
{
public:
	FString Name;
	EEditorStandartElementPropertyType Type;
	
	explicit FEditorStandartElementProperty(FString InName, EEditorStandartElementPropertyType InType, const int8_t& InValue) : Name(InName), Type(InType) { Set(InValue); }
	explicit FEditorStandartElementProperty(FString InName, EEditorStandartElementPropertyType InType)                        : Name(InName), Type(InType) {}
	
	void Set(const int8_t& Value) { Data = Value; }
	int8_t Get() const { return Data; }
	
private:
	int8_t Data = 0;
};

struct FEditorStandartElementConnection 
{
public:
	FEditorStandartFace* ElementFrom;
	FEditorStandartFace* ElementTo;
};
