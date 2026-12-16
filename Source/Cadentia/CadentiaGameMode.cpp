#include "CadentiaGameMode.h"
#include "Engine/World.h"
#include "GameFramework/PlayerStart.h"

#include "CadentiaState.h"
#include "CadentiaJoin.h"
#include "Engine/NetDriver.h"
#include "GameFramework/GameSession.h"

ACadentiaGameMode::ACadentiaGameMode()
{
    GameStateClass = ACadentiaState::StaticClass();
    PlayerStateClass = ACadentiaPlayerState::StaticClass();
    PlayerControllerClass = ACadentiaController::StaticClass();
#if !UE_SERVER
    HUDClass = ACadentiaHUD::StaticClass();
#endif
}

void ACadentiaGameMode::InitGame(const FString& MapName, const FString& Options, FString& ErrorMessage)
{
    Super::InitGame(MapName, Options, ErrorMessage);
#if WITH_SERVER_CODE
    if (!IsRunningDedicatedServer()) return;
    FParse::Value(FCommandLine::Get(), TEXT("Capacity="), Capacity);
    if (Capacity < 1 || Capacity > Cadentia::MaxPlayers)
    {
        ErrorMessage = TEXT("Capacity must be between 1 and 5");
        UE_LOG(LogTemp, Error, TEXT("%s"), *ErrorMessage);
        FPlatformMisc::RequestExitWithStatus(false, 2);
        return;
    }
    GameSession->MaxPlayers = Capacity;
    if (!ErrorMessage.IsEmpty() || !MapName.EndsWith(TEXT("Template_Default")))
    {
        return;
    }

    for (const float Y : {-200.f, 200.f})
    {
        if (!GetWorld()->SpawnActor<APlayerStart>(FVector(0, Y, 120), FRotator::ZeroRotator))
        {
            ErrorMessage = TEXT("Could not create test level player start");
            return;
        }
    }
#endif
}

void ACadentiaGameMode::StartPlay()
{
    Super::StartPlay();
#if WITH_SERVER_CODE
    if (!IsRunningDedicatedServer()) return;
    UNetDriver* Driver = GetWorld()->GetNetDriver();
    if (!Driver || !GetWorld()->GetMapName().EndsWith(TEXT("Template_Default")))
    {
        UE_LOG(LogTemp, Error, TEXT("Server not ready: check map and UDP port"));
        FPlatformMisc::RequestExitWithStatus(false, 2);
        return;
    }
    auto& Snapshot = GetGameState<ACadentiaState>()->Encounter;
    Snapshot.EncounterId = FGuid::NewGuid();
    UE_LOG(LogTemp, Display, TEXT("CADENTIA_READY map=%s endpoint=%s capacity=%d"),
        *GetWorld()->GetMapName(), *Driver->LowLevelGetNetworkNumber(), Capacity);
#endif
}

void ACadentiaGameMode::PreLogin(const FString& Options, const FString& Address,
    const FUniqueNetIdRepl& Id, FString& Error)
{
    Super::PreLogin(Options, Address, Id, Error);
#if WITH_SERVER_CODE
    if (GetNumPlayers() >= Capacity) Error = TEXT("Map is full");
#endif
}

void ACadentiaGameMode::PostLogin(APlayerController* Player)
{
    Super::PostLogin(Player);
#if WITH_SERVER_CODE
    if (IsRunningDedicatedServer())
    {
        Player->GetPlayerState<ACadentiaPlayerState>()->PublicId = FGuid::NewGuid();
        GetGameState<ACadentiaState>()->Encounter.bActive = true;
    }
#endif
}
