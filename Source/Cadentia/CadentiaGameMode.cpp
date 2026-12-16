#include "CadentiaGameMode.h"
#include "Engine/World.h"
#include "GameFramework/PlayerStart.h"

void ACadentiaGameMode::InitGame(const FString& MapName, const FString& Options, FString& ErrorMessage)
{
    Super::InitGame(MapName, Options, ErrorMessage);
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
}
