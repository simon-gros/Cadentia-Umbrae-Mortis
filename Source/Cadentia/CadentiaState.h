#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameStateBase.h"
#include "GameFramework/PlayerState.h"
#include "GameFramework/DefaultPawn.h"
#include "CadentiaState.generated.h"

namespace Cadentia
{
    constexpr int32 Protocol = 1;
    constexpr int32 MaxPlayers = 5;
    constexpr int32 RulesVersion = 1;
}

USTRUCT()
struct FEncounterSnapshot
{
    GENERATED_BODY()

    UPROPERTY()
    FGuid EncounterId;

    UPROPERTY()
    int32 Version = Cadentia::RulesVersion;

    UPROPERTY()
    bool bActive = false;
};

UCLASS()
class ACadentiaState : public AGameStateBase
{
    GENERATED_BODY()
public:
    UPROPERTY(Replicated)
    FEncounterSnapshot Encounter;
    virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;
};

UCLASS()
class ACadentiaPlayerState : public APlayerState
{
    GENERATED_BODY()
public:
    UPROPERTY(Replicated)
    FGuid PublicId;
    UPROPERTY(Replicated)
    FGuid SessionId;
    virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;
};

UCLASS()
class ACadentiaPawn : public ADefaultPawn
{
    GENERATED_BODY()
public:
    UPROPERTY(Replicated)
    FGuid PawnId;
    virtual void PossessedBy(AController* NewController) override;
    virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;
};
