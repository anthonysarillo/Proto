// Sarillo Creative Co.

#pragma once

#include "CoreMinimal.h"
#include "Characters/ProtoCharacter.h"
#include "ProtoNonPlayer.generated.h"

UCLASS()
class PROTO_API AProtoNonPlayer : public AProtoCharacter
{
	GENERATED_BODY()

public:
	// Sets default values for this character's properties
	AProtoNonPlayer();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;
};
