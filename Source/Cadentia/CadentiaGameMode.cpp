#include "CadentiaGameMode.h"
#include "Engine/World.h"
#include "EngineUtils.h"
#include "Kismet/GameplayStatics.h"
#include "GameFramework/PlayerStart.h"

#include "CadentiaState.h"
#include "CadentiaJoin.h"
#include "Engine/NetDriver.h"
#include "GameFramework/GameSession.h"

ACadentiaGameMode::ACadentiaGameMode()
{
    DefaultPawnClass = ACadentiaPawn::StaticClass();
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
    if (!Error.IsEmpty()) return;
    if (UGameplayStatics::ParseOption(Options, TEXT("Release")) != TEXT(CAD_RELEASE))
        Error = TEXT("Version mismatch. Update the client.");
    else if (UGameplayStatics::ParseOption(Options, TEXT("Protocol")) != FString::FromInt(Cadentia::Protocol))
        Error = TEXT("Protocol mismatch. Update the client.");
    else if (UGameplayStatics::ParseOption(Options, TEXT("ContentId")) != TEXT(CAD_CONTENT))
        Error = TEXT("Content mismatch. Verify game files.");
    else if (GetNumPlayers() >= Capacity)
        Error = TEXT("Map is full");
    if (!Error.IsEmpty())
        UE_LOG(LogTemp, Warning, TEXT("CAD_REJECT event=%s instance=%s build=%s reason=%s"),
            *FGuid::NewGuid().ToString(), *GetGameState<ACadentiaState>()->Encounter.EncounterId.ToString(),
            TEXT(CAD_RELEASE), *Error);
#endif
}

#if WITH_SERVER_CODE
static void TraceSeat(UWorld* World, const TCHAR* Action, ACadentiaPlayerState* State, int32 Seats)
{
    int32 Pawns = 0;
    for (TActorIterator<ACadentiaPawn> It(World); It; ++It) ++Pawns;
    auto& Snapshot = World->GetGameState<ACadentiaState>()->Encounter;
    const auto* Pawn = State->GetPawn<ACadentiaPawn>();
    UE_LOG(LogTemp, Display, TEXT("CAD_%s event=%s instance=%s build=%s protocol=%d content=%s connection=%d session=%s player=%s pawn=%s seats=%d pawns=%d"),
        Action, *FGuid::NewGuid().ToString(), *Snapshot.EncounterId.ToString(), TEXT(CAD_RELEASE),
        Cadentia::Protocol, TEXT(CAD_CONTENT), State->GetPlayerId(), *State->SessionId.ToString(),
        *State->PublicId.ToString(), Pawn ? *Pawn->PawnId.ToString() : TEXT("none"),
        Seats, Pawns);
}
#endif

void ACadentiaGameMode::PostLogin(APlayerController* Player)
{
    Super::PostLogin(Player);
#if WITH_SERVER_CODE
    if (!IsRunningDedicatedServer()) return;
    auto* State = Player->GetPlayerState<ACadentiaPlayerState>();
    State->PublicId = FGuid::NewGuid();
    State->SessionId = FGuid::NewGuid();
    ActiveSessions.Add(State->SessionId);
    GetGameState<ACadentiaState>()->Encounter.bActive = true;
    TraceSeat(GetWorld(), TEXT("JOIN"), State, ActiveSessions.Num());
#endif
}

void ACadentiaGameMode::Logout(AController* Exiting)
{
    Super::Logout(Exiting);
#if WITH_SERVER_CODE
    auto* State = Exiting->GetPlayerState<ACadentiaPlayerState>();
    if (!IsRunningDedicatedServer() || !State || !State->SessionId.IsValid()) return;
    ActiveSessions.Remove(State->SessionId);
    GetGameState<ACadentiaState>()->Encounter.bActive = !ActiveSessions.IsEmpty();
    TraceSeat(GetWorld(), TEXT("LEAVE"), State, ActiveSessions.Num());
    State->SessionId.Invalidate();
#endif
}
