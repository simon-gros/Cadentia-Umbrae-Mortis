#pragma once

#include "CoreMinimal.h"
#include "Engine/GameInstance.h"
#include "GameFramework/HUD.h"
#include "GameFramework/PlayerController.h"
#include "CadentiaJoin.generated.h"

UCLASS()
class UCadentiaInstance : public UGameInstance
{
    GENERATED_BODY()
public:
    virtual void Init() override;
    virtual void Shutdown() override;
    FString Endpoint = TEXT("127.0.0.1:7777");
    FString Message = TEXT("Disconnected");
    bool bConnecting = false;
};

UCLASS()
class ACadentiaController : public APlayerController
{
    GENERATED_BODY()
public:
    virtual void PlayerTick(float DeltaSeconds) override;
    UFUNCTION(Exec)
    void JoinMap();
    float UntilSample = 0;
    FString LastRoster;
};

UCLASS()
class ACadentiaHUD : public AHUD
{
    GENERATED_BODY()
public:
    virtual void DrawHUD() override;
};
