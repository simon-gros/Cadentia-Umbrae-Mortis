#include "CadentiaJoin.h"
#include "CadentiaState.h"
#include "Engine/Engine.h"
#include "Engine/World.h"
#if !UE_SERVER
#include "Engine/Canvas.h"
#include "InputCoreTypes.h"
#endif

void UCadentiaInstance::Init()
{
    Super::Init();
#if !UE_SERVER
    FParse::Value(FCommandLine::Get(), TEXT("Endpoint="), Endpoint);
    GEngine->OnNetworkFailure().AddWeakLambda(this,
        [this](UWorld*, UNetDriver*, ENetworkFailure::Type, const FString& Detail)
        {
            bConnecting = false;
            Message = TEXT("Connection failed. Check the address and retry.");
            if (Detail.Contains(TEXT("mismatch")) || Detail == TEXT("Map is full")) Message = Detail;
            UE_LOG(LogTemp, Warning, TEXT("CADENTIA_JOIN_FAILED %s"), *Detail);
        });
    UE_LOG(LogTemp, Display, TEXT("CADENTIA_DISCONNECTED %s"), *Endpoint);
#endif
}

void UCadentiaInstance::Shutdown()
{
#if !UE_SERVER
    GEngine->OnNetworkFailure().RemoveAll(this);
#endif
    UE_LOG(LogTemp, Display, TEXT("CADENTIA_STOP"));
    Super::Shutdown();
}

void ACadentiaController::JoinMap()
{
#if !UE_SERVER
    auto* Session = GetGameInstance<UCadentiaInstance>();
    if (!IsLocalController() || GetNetMode() != NM_Standalone || Session->bConnecting) return;
    Session->bConnecting = true;
    Session->Message = TEXT("Connecting...");
    FString Protocol = FString::FromInt(Cadentia::Protocol);
    FString Content = TEXT(CAD_CONTENT);
#if !UE_BUILD_SHIPPING
    if (FParse::Param(FCommandLine::Get(), TEXT("BadProtocol"))) Protocol = TEXT("invalid");
    if (FParse::Param(FCommandLine::Get(), TEXT("BadContent"))) Content = TEXT("invalid");
#endif
    ClientTravel(Session->Endpoint + FString::Printf(TEXT("?Release=%s?Protocol=%s?ContentId=%s"),
        TEXT(CAD_RELEASE), *Protocol, *Content), TRAVEL_Absolute);
#endif
}

void ACadentiaController::PlayerTick(float DeltaSeconds)
{
    Super::PlayerTick(DeltaSeconds);
#if !UE_SERVER
    if (GetNetMode() != NM_Client)
    {
        if (WasInputKeyJustPressed(EKeys::Enter)) JoinMap();
        return;
    }
    GetGameInstance<UCadentiaInstance>()->bConnecting = false;
#if !UE_BUILD_SHIPPING
    UntilSample -= DeltaSeconds;
    if (UntilSample > 0) return;
    UntilSample = 1;
    auto* WorldState = GetWorld()->GetGameState<ACadentiaState>();
    auto* Self = GetPlayerState<ACadentiaPlayerState>();
    auto* Owned = Cast<ACadentiaPawn>(GetPawn());
    if (!WorldState || !WorldState->Encounter.bActive || !Self || !Self->SessionId.IsValid()
        || !Owned || Owned->GetController() != this || Owned->GetPlayerState() != Self) return;
    TArray<FString> Members;
    for (APlayerState* Entry : WorldState->PlayerArray)
    {
        auto* Member = Cast<ACadentiaPlayerState>(Entry);
        if (!Member || !Member->PublicId.IsValid()) return;
        auto* Avatar = Member->GetPawn<ACadentiaPawn>();
        if (!Avatar || !Avatar->PawnId.IsValid() || Avatar->IsLocallyControlled() != (Member == Self)) return;
        Members.Add(Member->PublicId.ToString() + TEXT(":") + Avatar->PawnId.ToString());
    }
    Members.Sort();
    FString Roster = FString::Join(Members, TEXT(","));
    if (Roster == LastRoster && !FParse::Param(FCommandLine::Get(), TEXT("TraceRoster"))) return;
    LastRoster = Roster;
    UE_LOG(LogTemp, Display, TEXT("CAD_VIEW event=%s instance=%s build=%s session=%s player=%s pawn=%s seats=%d roster=%s"),
        *FGuid::NewGuid().ToString(), *WorldState->Encounter.EncounterId.ToString(), TEXT(CAD_RELEASE),
        *Self->SessionId.ToString(), *Self->PublicId.ToString(), *Owned->PawnId.ToString(), Members.Num(), *Roster);
#endif
#endif
}

void ACadentiaHUD::DrawHUD()
{
    Super::DrawHUD();
#if !UE_SERVER
    if (!Canvas || GetNetMode() != NM_Standalone) return;
    const auto* Session = GetGameInstance<UCadentiaInstance>();
    const float S = FMath::Min(Canvas->SizeX / 960.f, Canvas->SizeY / 540.f);
    const float X = Canvas->SizeX * .12f;
    const float Y = Canvas->SizeY * .30f;
    const FLinearColor Gold(.92f, .63f, .24f);
    DrawRect(FLinearColor(.009f, .015f, .024f), 0, 0, Canvas->SizeX, Canvas->SizeY);
    DrawText(TEXT("CADENTIA  /  UMBRAE MORTIS"), Gold, X, Y, nullptr, 2.4f*S);
    DrawRect(Gold, X, Y + 52*S, 92*S, 2*S);
    DrawText(Session->Message, FLinearColor::White, X, Y+80*S, nullptr, 1.6f*S);
    DrawText(Session->Endpoint, FLinearColor::Gray, X, Y+115*S, nullptr, 1.4f*S);
    if (!Session->bConnecting)
        DrawText(TEXT("[ ENTER ]   Join map"), Gold, X, Y+175*S, nullptr, 1.6f*S);
#endif
}
