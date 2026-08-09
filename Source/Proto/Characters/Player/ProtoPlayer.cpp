// Sarillo Creative Co.


#include "ProtoPlayer.h"


AProtoPlayer::AProtoPlayer()
{
	PrimaryActorTick.bCanEverTick = false;
}

void AProtoPlayer::PostInitializeComponents()
{
	Super::PostInitializeComponents();
}

void AProtoPlayer::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);
}

void AProtoPlayer::PossessedBy(AController* NewController)
{
	Super::PossessedBy(NewController);
}

void AProtoPlayer::HandleDeath()
{
	Super::HandleDeath();
}




