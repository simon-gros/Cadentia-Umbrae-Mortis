#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "CadentiaGameMode.generated.h"

UCLASS()
class ACadentiaGameMode : public AGameModeBase
{
    GENERATED_BODY()

public:
    ACadentiaGameMode();
    virtual void StartPlay() override;
    virtual void Logout(AController* Exiting) override;
    virtual void PostLogin(APlayerController* Player) override;
    virtual void PreLogin(const FString& Options, const FString& Address, const FUniqueNetIdRepl& Id, FString& Error) override;
    int32 Capacity = 5;
    TSet<FGuid> ActiveSessions;
    virtual void InitGame(const FString& MapName, const FString& Options, FString& ErrorMessage) override;
};
