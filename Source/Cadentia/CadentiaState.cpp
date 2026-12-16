#include "CadentiaState.h"
#include "Net/UnrealNetwork.h"

void ACadentiaState::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
    Super::GetLifetimeReplicatedProps(OutLifetimeProps);
    DOREPLIFETIME(ACadentiaState, Encounter);
}

void ACadentiaPlayerState::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
    Super::GetLifetimeReplicatedProps(OutLifetimeProps);
    DOREPLIFETIME(ACadentiaPlayerState, PublicId);
    DOREPLIFETIME_CONDITION(ACadentiaPlayerState, SessionId, COND_OwnerOnly);
}

void ACadentiaPawn::PossessedBy(AController* NewController)
{
    if (!PawnId.IsValid()) PawnId = FGuid::NewGuid();
    Super::PossessedBy(NewController);
}

void ACadentiaPawn::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
    Super::GetLifetimeReplicatedProps(OutLifetimeProps);
    DOREPLIFETIME(ACadentiaPawn, PawnId);
}
