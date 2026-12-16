#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "CadentiaGameMode.generated.h"

UCLASS()
class ACadentiaGameMode : public AGameModeBase
{
    GENERATED_BODY()

public:
    virtual void InitGame(const FString& MapName, const FString& Options, FString& ErrorMessage) override;
};
