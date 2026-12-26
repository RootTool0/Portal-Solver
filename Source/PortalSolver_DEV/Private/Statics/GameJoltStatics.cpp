// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#include "Statics/GameJoltStatics.h"

#include "HttpModule.h"
#include "IImageWrapper.h"
#include "IImageWrapperModule.h"
#include "Settings/PortalSolverSettings.h"
#include "PortalSolverMacros.h"
#include "PortalSolverUtilities.h"
#include "GenericPlatform/GenericPlatformHttp.h"
#include "Interfaces/IHttpRequest.h"
#include "Interfaces/IHttpResponse.h"

// roottool wBDSJR
// thatonehelljumper NEmogX
// TestSetTrophie 266611 true

FString MakeSignature(const FString& URL)
{
    FString Full = URL + GAMEJOLT_SUBSYSTEM_PRIVATE_KEY;
    FMD5 MD5;
    MD5.Update((const uint8*)TCHAR_TO_ANSI(*Full), Full.Len());
    uint8 Digest[16];
    MD5.Final(Digest);
    return BytesToHex(Digest, 16).ToLower();
}

FString MakeURL(const FString& Endpoint, const TMap<FString, FString>& Params)
{
    FString Query;
    for(const auto& Pair : Params)
        Query += Pair.Key + TEXT("=") + FGenericPlatformHttp::UrlEncode(Pair.Value) + TEXT("&");
    
    Query = Query.LeftChop(1); // remove last &
    
    const FString URL = FString::Printf(TEXT("https://api.gamejolt.com/api/game/v1_2/%s/?"), *Endpoint) + Query;
    const FString FullURL = URL + TEXT("&signature=") + MakeSignature(URL);
    
    UE_LOG(LogTemp, Warning, TEXT("FullURL: %s"), *FullURL);
    return FullURL;
}

void PerformJSONRequest(const FString& URL, const FString& Verb, const FString& Content, const TFunction<void(bool bSuccess, const TSharedPtr<FJsonObject>& JsonObject, const FString& ErrorMessage)>& Callback)
{
    TSharedRef<IHttpRequest, ESPMode::ThreadSafe> Request = FHttpModule::Get().CreateRequest();
    Request->SetURL(URL);
    Request->SetVerb(Verb);
    
    Request->SetHeader(TEXT("User-Agent"), TEXT("X-UnrealEngine-Agent"));
    Request->SetHeader(TEXT("Content-Type"), TEXT("application/json"));
    
    if(!Content.IsEmpty()) Request->SetContentAsString(Content);
    
    Request->OnProcessRequestComplete().BindLambda([Callback](FHttpRequestPtr Request, FHttpResponsePtr Response, bool bSuccess)
    {
        if (!bSuccess || !Response.IsValid())
        {
            Callback(false, nullptr, "Request failed or response is invalid");
            return;
        }

        if (Response->GetResponseCode() != 200)
        {
            Callback(false, nullptr, FString::Printf(TEXT("HTTP error %d"), Response->GetResponseCode()));
            return;
        }
        
        UE_LOG(LogTemp, Log, TEXT("GetContentAsString: %s"), *Response->GetContentAsString());

        TSharedPtr<FJsonObject> JsonObject;
        TSharedRef<TJsonReader<>> Reader = TJsonReaderFactory<>::Create(Response->GetContentAsString());
        if (!FJsonSerializer::Deserialize(Reader, JsonObject) || !JsonObject.IsValid())
        {
            Callback(false, nullptr, "Failed to parse JSON response");
            return;
        }

        Callback(true, JsonObject, "");
    });
    
    Request->ProcessRequest();
}

void DownloadImageAsTexture(FString ImageURL, const FString& ReplaceSizeFrom, const FString& ReplaceSizeTo, TFunction<void()> Callback)
{
    TSharedRef<IHttpRequest, ESPMode::ThreadSafe> Request = FHttpModule::Get().CreateRequest();
    if (ReplaceSizeFrom != "" && ReplaceSizeTo != "")
        ImageURL = ImageURL.Replace(*ReplaceSizeFrom, *ReplaceSizeTo);
    
    Request->SetURL(ImageURL);
    Request->SetVerb("GET");
    Request->SetHeader("User-Agent", "X-UnrealEngine-Agent");
    Request->OnProcessRequestComplete().BindLambda(
        [Callback](FHttpRequestPtr Request, FHttpResponsePtr Response, bool bSuccess)
        {
            if(!bSuccess || !Response.IsValid() || Response->GetContentLength() == 0) { FGameJoltStatics::Avatar = FImage(); Callback(); return; }
            
            const TArray<uint8>& RawData = Response->GetContent();
            IImageWrapperModule& ImageWrapperModule = FModuleManager::LoadModuleChecked<IImageWrapperModule>(FName("ImageWrapper"));
            EImageFormat Format = ImageWrapperModule.DetectImageFormat(RawData.GetData(), RawData.Num());
            
            if(Format == EImageFormat::Invalid) { FGameJoltStatics::Avatar = FImage(); Callback(); return; }
            
            TSharedPtr<IImageWrapper> ImageWrapper = ImageWrapperModule.CreateImageWrapper(Format);
            if(!ImageWrapper.IsValid() || !ImageWrapper->SetCompressed(RawData.GetData(), RawData.Num())) { FGameJoltStatics::Avatar = FImage(); Callback(); return; }
            
            TArray<uint8> RawPixels;
            if(!ImageWrapper->GetRaw(ERGBFormat::BGRA, 8, RawPixels)) { FGameJoltStatics::Avatar = FImage(); Callback(); return; }
            
            FGameJoltStatics::Avatar.SizeX = ImageWrapper->GetWidth();
            FGameJoltStatics::Avatar.SizeY = ImageWrapper->GetHeight();
            FGameJoltStatics::Avatar.Format = ERawImageFormat::BGRA8;
            FGameJoltStatics::Avatar.NumSlices = 1;
            FGameJoltStatics::Avatar.RawData = MoveTemp(RawPixels);
            Callback();
        });
    
    Request->ProcessRequest();
}

FString DecodeJsonUnicode(const FString& EscapedInput)
{
    FString Decoded;
    bool bSuccess = true;
    
    for(int32 i = 0; i < EscapedInput.Len(); )
    {
        if (EscapedInput[i] == '\\' && i + 5 < EscapedInput.Len() && EscapedInput[i + 1] == 'u')
        {
            FString HexPart = EscapedInput.Mid(i + 2, 4);
            
            if (HexPart.IsNumeric())
            {
                const TCHAR* HexStr = *HexPart;
                TCHAR* EndPtr;
                uint32 UnicodeCodepoint = FCString::Strtoi(HexStr, &EndPtr, 16);
                
                if (EndPtr != HexStr)
                {
                    Decoded.AppendChar(static_cast<TCHAR>(UnicodeCodepoint));
                    i += 6;
                    continue;
                }
            }
            
            bSuccess = false;
        }
        
        Decoded.AppendChar(EscapedInput[i]);
        ++i;
    }
    
    if (bSuccess) return Decoded;
    
    return EscapedInput;
}

void FGameJoltStatics::Initialize()
{
    if(IsLogined()) LoadUserData();
}

void FGameJoltStatics::TryLogin(const FString& LoginUsername, const FString& LoginToken, void (*Callback)(bool))
{
    TMap<FString, FString> Params =
    {
        { L"game_id",    GAMEJOLT_SUBSYSTEM_GAME_ID },
        { L"username",   LoginUsername              },
        { L"user_token", LoginToken                 }
    };
    
    PerformJSONRequest(MakeURL("users/auth", Params), "GET", "",
        [LoginUsername, LoginToken, Callback](bool bRequestSuccess, const TSharedPtr<FJsonObject>& JsonObject, const FString& ErrorMessage)
        {
            if(!bRequestSuccess || !JsonObject.IsValid() || !JsonObject->HasField(L"response")) { Callback(false); return; }
            
            const TSharedPtr<FJsonObject>& Response = JsonObject->GetObjectField(L"response");
            if(!Response->HasField(L"success") || Response->GetStringField(L"success") != "true") { Callback(false); return; }
            
            FPortalSolverSettings::GameJolt_Username = LoginUsername;
            FPortalSolverSettings::GameJolt_Token = LoginToken;
            
            LoadUserData();
            Callback(true);
        }
    );
}

void FGameJoltStatics::Logout()
{
    ResetUserData();
    
    FPortalSolverSettings::GameJolt_Username = "";
    FPortalSolverSettings::GameJolt_Token = "";
}

bool FGameJoltStatics::IsLogined()
{
    return FPortalSolverSettings::GameJolt_Username != "" && FPortalSolverSettings::GameJolt_Token != "";
}

void FGameJoltStatics::SetTrophie(int32 TrophieID, bool IsAdd)
{
    if(!FGameJoltStatics::IsLogined()) return;
    
    IsAdd ? TrophieIDs.AddUnique(TrophieID) : TrophieIDs.Remove(TrophieID);
    
    TMap<FString, FString> Params =
    {
        { L"game_id",    GAMEJOLT_SUBSYSTEM_GAME_ID               },
        { L"username",   FPortalSolverSettings::GameJolt_Username },
        { L"user_token", FPortalSolverSettings::GameJolt_Token    },
        { L"trophy_id",  FString::FromInt(TrophieID)              }
    };
    
    PerformJSONRequest(MakeURL(IsAdd ? L"trophies/add-achieved" : L"trophies/remove-achieved", Params), "GET", "",
        [](bool bRequestSuccess, const TSharedPtr<FJsonObject>& JsonObject, const FString& ErrorMessage) {});
}

void FGameJoltStatics::SendSpeedrunScore(int32 TimeMs)
{
    if(!IsLogined())
    {
        GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Red, "1");
        return;
    }
    
    const FString ScoreText = FPortalSolverUtilities::FormatMilliseconds(TimeMs);
    const FString SortValue = FString::FromInt(TimeMs);
    
    TMap<FString, FString> Params =
    {
        { TEXT("game_id"),   GAMEJOLT_SUBSYSTEM_GAME_ID               },
        { TEXT("username"),  FPortalSolverSettings::GameJolt_Username },
        { TEXT("user_token"),FPortalSolverSettings::GameJolt_Token    },
        { TEXT("score"),     ScoreText                                },
        { TEXT("sort"),      SortValue                                },
        { TEXT("table_id"),  GAMEJOLT_SUBSYSTEM_SCOREBOARD_ID         }
    };
    
    PerformJSONRequest(MakeURL(TEXT("scores/add"), Params), TEXT("GET"), TEXT(""),
        [](bool bRequestSuccess, const TSharedPtr<FJsonObject>& JsonObject, const FString& ErrorMessage) {});
    
    /*
    FString URL = MakeURL(TEXT("scores/add"), Params);
    PerformJSONRequest(URL, TEXT("GET"), TEXT(""),
        [](bool bRequestSuccess, const TSharedPtr<FJsonObject>& JsonObject, const FString& ErrorMessage)
        {
            if(!bRequestSuccess || !JsonObject.IsValid() || !JsonObject->HasField(TEXT("response"))) return;
            
            const TSharedPtr<FJsonObject>& Response = JsonObject->GetObjectField(TEXT("response"));
            bSuccess = (Response->GetStringField(TEXT("success")) == TEXT("true"));
            
            Callback(bSuccess);
        });
    */
}

void FGameJoltStatics::LoadSpeedrunScores()
{    
    TMap<FString, FString> Params =
    {
        { L"game_id",  GAMEJOLT_SUBSYSTEM_GAME_ID       },
        { L"table_id", GAMEJOLT_SUBSYSTEM_SCOREBOARD_ID },
        { L"limit",    "10"                             }
    };
    
    PerformJSONRequest(MakeURL(TEXT("scores"), Params), "GET", "",
        [](bool bRequestSuccess, const TSharedPtr<FJsonObject>& JsonObject, const FString& ErrorMessage)
        {
            if(bRequestSuccess && JsonObject.IsValid() && JsonObject->HasField(L"response"))
            {
                const TSharedPtr<FJsonObject>& Response = JsonObject->GetObjectField(L"response");
                if(Response->HasField(L"success") && Response->GetStringField(L"success") == "true")
                {
                    if(Response->HasField(L"scores"))
                    {
                        SpeedrunScores.Empty();
                        const TArray<TSharedPtr<FJsonValue>>& ScoresArray = Response->GetArrayField(L"scores");
                        
                        for(const TSharedPtr<FJsonValue>& ScoreValue : ScoresArray)
                        {
                            const TSharedPtr<FJsonObject>& ScoreObject = ScoreValue->AsObject();
                            FGameJoltScoreData ScoreData;
                            
                            if(ScoreObject->HasField(L"user"))       ScoreData.Username  = ScoreObject->GetStringField(L"user");
                            if(ScoreObject->HasField(L"score"))      ScoreData.ScoreText = ScoreObject->GetStringField(L"score");
                            if(ScoreObject->HasField(L"sort"))       ScoreData.SortValue = FCString::Atoi(*ScoreObject->GetStringField(L"sort"));
                            if(ScoreObject->HasField(L"extra_data")) ScoreData.ExtraData = ScoreObject->GetStringField(L"extra_data");
                            
                            SpeedrunScores.Add(ScoreData);
                        }
                        
                        SpeedrunScores.Sort([](const FGameJoltScoreData& A, const FGameJoltScoreData& B) { return A.SortValue < B.SortValue; });
                        
                        if(SpeedrunScoresLoadedCallback) SpeedrunScoresLoadedCallback();
                        return;
                    }
                }
            }
            
            if(SpeedrunScoresLoadedCallback) SpeedrunScoresLoadedCallback();
        }
    );
}

UTexture2D* FGameJoltStatics::GetAvatarAsTexture()
{
    UTexture2D* NewTexture = UTexture2D::CreateTransient(Avatar.SizeX, Avatar.SizeY, PF_B8G8R8A8);
    if(!NewTexture) return nullptr;
    
    void* TextureData = NewTexture->GetPlatformData()->Mips[0].BulkData.Lock(LOCK_READ_WRITE);
    FMemory::Memcpy(TextureData, Avatar.RawData.GetData(), Avatar.RawData.Num());
    NewTexture->GetPlatformData()->Mips[0].BulkData.Unlock();
    
    NewTexture->SRGB = true;
    NewTexture->UpdateResource();
    
    return NewTexture;
}

void FGameJoltStatics::LoadUserData()
{
    /*
    if(!IsLogined())
    {
        ResetUserData();
        if(UserDataLoadedCallback) UserDataLoadedCallback();
        return;
    }
    */
    
    TMap<FString, FString> Params =
    {
        { L"game_id",  GAMEJOLT_SUBSYSTEM_GAME_ID               },
        { L"username", FPortalSolverSettings::GameJolt_Username },
        { L"user_id",  FPortalSolverSettings::GameJolt_Token    }
    };
    
    PerformJSONRequest(MakeURL(TEXT("users"), Params), "GET", "",
        [](bool bRequestSuccess, const TSharedPtr<FJsonObject>& JsonObject, const FString& ErrorMessage)
        {
            Nickname = "";
            Description = "";
            TrophieIDs.Empty();
            
            if(!bRequestSuccess || !JsonObject.IsValid() || !JsonObject->HasField(L"response")) { if(UserDataLoadedCallback) UserDataLoadedCallback(); return; }
            
            const TSharedPtr<FJsonObject>& Response = JsonObject->GetObjectField(L"response");
            if(!Response->HasField(L"success") || Response->GetStringField(L"success") != "true") { if(UserDataLoadedCallback) UserDataLoadedCallback(); return; }
            
            const TArray<TSharedPtr<FJsonValue>>* TrophiesArray;
            if(Response->TryGetArrayField(L"trophies", TrophiesArray) && TrophiesArray->IsEmpty())
                for(const TSharedPtr<FJsonValue> Trophie : *TrophiesArray)
                    if(Trophie->AsObject()->GetStringField(L"achieved") != "false")
                        TrophieIDs.Add(FCString::Atoi(*Trophie->AsObject()->GetStringField(L"id")));
            
            const TArray<TSharedPtr<FJsonValue>>* UsersArray;
            if(!Response->TryGetArrayField(L"users", UsersArray) || UsersArray->IsEmpty()) { if(UserDataLoadedCallback) UserDataLoadedCallback(); return; }
            
            const TSharedPtr<FJsonObject>& User = (*UsersArray)[0]->AsObject();
            if(User->HasField(L"developer_name")) Nickname = DecodeJsonUnicode(User->GetStringField(L"developer_name"));
            if(User->HasField(L"developer_description")) Description = User->GetStringField(L"developer_description");
            if(User->HasField(L"avatar_url"))
            {
                DownloadImageAsTexture(User->GetStringField(L"avatar_url"), L"60", L"200", []() { if(UserDataLoadedCallback) UserDataLoadedCallback(); });
                return;
            }
        }
    );
}

void FGameJoltStatics::ResetUserData()
{
    FPortalSolverSettings::GameJolt_Username = "";
    FPortalSolverSettings::GameJolt_Token = "";
    
    Avatar = FImage();
    Nickname = "";
    Description = "";
    TrophieIDs.Empty();
}
