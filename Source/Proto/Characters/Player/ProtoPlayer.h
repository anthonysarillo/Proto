// Sarillo Creative Co.

#pragma once

#include "CoreMinimal.h"
#include "Characters/ProtoCharacter.h"
#include "ProtoPlayer.generated.h"

UCLASS()
class PROTO_API AProtoPlayer : public AProtoCharacter
{
	GENERATED_BODY()

public:
	AProtoPlayer();
	virtual void PostInitializeComponents() override;
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;
	virtual void PossessedBy(AController* NewController) override;

protected:
	virtual void HandleDeath() override;

private:
	
	

	
	
	
};
