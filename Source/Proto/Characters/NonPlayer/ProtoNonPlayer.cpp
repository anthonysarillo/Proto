// Sarillo Creative Co.


#include "ProtoNonPlayer.h"


// Sets default values
AProtoNonPlayer::AProtoNonPlayer()
{
	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
}

// Called when the game starts or when spawned
void AProtoNonPlayer::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void AProtoNonPlayer::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

// Called to bind functionality to input
void AProtoNonPlayer::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);
}

