// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.


#include "Subsystems/AntiCheatSubsystem.h"


/*
DEFINE_LOG_CATEGORY_STATIC(LogAntiCheat, Log, All)

#pragma pack(push, 1)
struct JumpHook
{
	uint8 opcode = 0xFF; // jmp [rip+0]
	uint8 modrm = 0x25;  // modrm для rip-relative
	uint32 disp = 0;     // смещение до адреса
	uint64 addr = 0;     // куда прыгать
};
#pragma pack(pop)

static void WriteJump(void* src, void* dst)
{
	DWORD old;
	VirtualProtect(src, 14, PAGE_EXECUTE_READWRITE, &old);

	JumpHook hook{};
	hook.disp = 0; // rip+0
	hook.addr = (uint64)dst;
	memcpy(src, &hook, sizeof(hook));

	VirtualProtect(src, 14, old, &old);
	FlushInstructionCache(GetCurrentProcess(), src, 14);
}

static void* FindPattern(const char* pattern, const char* mask, void* start, size_t size)
{
	uint8* data = (uint8*)start;
	for (size_t i = 0; i < size - strlen(mask); ++i)
	{
		bool found = true;
		for (size_t j = 0; j < strlen(mask); ++j)
		{
			if (mask[j] == 'x' && data[i + j] != (uint8)pattern[j])
			{
				found = false;
				break;
			}
		}
		if (found) return data + i;
	}
	return nullptr;
}

bool UAntiCheatSubsystem::HookExec(UConsole* Self, const TCHAR* Cmd, FOutputDevice& Ar)
{
	UE_LOG(LogAntiCheat, Warning, TEXT("Console command executed: %s"), Cmd);

	/#1#/ Триггерим делегат
	if (GEngine)
	{
		if (auto* AC = <UAntiCheatSubsystem>())
		{
			GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Yellow, TEXT("[AntiCheatSubsystem] Cheats? Really?"));
		}
	}#1#

	// Вызываем оригинал
	return OriginalExec(Self, Cmd, &Ar);
}

// Трамплин — вызывает оригинальную функцию
static bool TrampolineExec(UConsole* Self, const TCHAR* Cmd, FOutputDevice& Ar)
{
	// Восстанавливаем оригинальные байты
	uint8 temp[14];
	memcpy(temp, UAntiCheatSubsystem::OriginalBytes, 14);
	memcpy(UAntiCheatSubsystem::TargetAddress, temp, 14);

	// Вызываем оригинал
	bool result = ((bool(*)(UConsole*, const TCHAR*, FOutputDevice*))UAntiCheatSubsystem::TargetAddress)(Self, Cmd, &Ar);

	// Ставим хук обратно
	WriteJump(UAntiCheatSubsystem::TargetAddress, &UAntiCheatSubsystem::HookExec);

	return result;
}

void LogLoadedModules()
{
	HANDLE proc = GetCurrentProcess();
	HMODULE mods[1024];
	DWORD cbNeeded;

	if (EnumProcessModules(proc, mods, sizeof(mods), &cbNeeded))
	{
		for (unsigned i = 0; i < (cbNeeded / sizeof(HMODULE)); ++i)
		{
			wchar_t name[MAX_PATH];
			if (GetModuleFileNameExW(proc, mods[i], name, MAX_PATH))
			{
				UE_LOG(LogAntiCheat, Log, TEXT("Loaded: %s"), name);
			}
		}
	}
}

static void* FindUConsoleExecExport()
{
	UConsole* C = GEngine->GameViewport->ViewportConsole;
	if (!C) return nullptr;

	// 0-й слот vtable == UConsole::Exec
	return (*reinterpret_cast<void***>(C))[0];
}
*/

void UAntiCheatSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
	Super::Initialize(Collection);

	/*
	// запускаем **на следующем кадре** – Viewport гарантированно создан
	FTimerHandle TH_Lol;
	GetWorld()->GetTimerManager().SetTimer(
		TH_Lol, this, &UAntiCheatSubsystem::InstallHook, 1.f, false);*/
}

/*
void UAntiCheatSubsystem::InstallHook()
{
	if (!GEngine || !GEngine->GameViewport) return;

	UConsole* C = GEngine->GameViewport->ViewportConsole;
	if (!C)        // если консоль ещё не создали – создаём временный
	{
		C = NewObject<UConsole>(GEngine->GameViewport);
		GEngine->GameViewport->ViewportConsole = C;
	}

	TargetAddress = (*reinterpret_cast<void***>(C))[0];   // 0-й слот vtable
	if (!TargetAddress)
	{
		UE_LOG(LogAntiCheat, Error, TEXT("UConsole::Exec vtable slot empty"));
		return;
	}

	memcpy(OriginalBytes, TargetAddress, 14);
	OriginalExec = (decltype(OriginalExec))&TrampolineExec;
	WriteJump(TargetAddress, &HookExec);

	UE_LOG(LogAntiCheat, Display, TEXT("UConsole hook installed at 0x%p"), TargetAddress);
	if (GEngine)
		GEngine->AddOnScreenDebugMessage(
			-1, 5.f, FColor::Green,
			FString::Printf(TEXT("[AC] Hooked UConsole::Exec at 0x%p"), TargetAddress));
}
*/

void UAntiCheatSubsystem::Deinitialize()
{
	/*if (TargetAddress)
	{
		DWORD old;
		VirtualProtect(TargetAddress, 14, PAGE_EXECUTE_READWRITE, &old);
		memcpy(TargetAddress, OriginalBytes, 14);
		VirtualProtect(TargetAddress, 14, old, &old);
		FlushInstructionCache(GetCurrentProcess(), TargetAddress, 14);
		
		UE_LOG(LogAntiCheat, Display, TEXT("UConsole hook removed"));
	}*/
	Super::Deinitialize();
}
