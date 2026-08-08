// Sarillo Creative Co.


#include "ProtoPlayer.h"


// Sets default values
AProtoPlayer::AProtoPlayer()
{
	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
}

// Called when the game starts or when spawned
void AProtoPlayer::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void AProtoPlayer::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

// Called to bind functionality to input
void AProtoPlayer::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);
}

