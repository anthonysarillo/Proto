// Sarillo Creative Co.

#pragma once

#include "CoreMinimal.h"
#include "Animation/AnimInstance.h"
#include "ProtoPlayerAnimInstance.generated.h"

class AProtoPlayer;
class UCharacterMovementComponent;

UCLASS()
class PROTO_API UProtoPlayerAnimInstance : public UAnimInstance
{
	GENERATED_BODY()
	
public:
	
private:
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, meta = (AllowPrivateAccess="true"))
	TObjectPtr<UCharacterMovementComponent> PlayerMovement;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, meta = (AllowPrivateAccess="true"))
	TObjectPtr<AProtoPlayer> ProtoPlayer;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, meta = (AllowPrivateAccess="true"))
	FVector Velocity;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, meta = (AllowPrivateAccess="true"))
	float Speed;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, meta = (AllowPrivateAccess="true"))
	float Direction;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, meta = (AllowPrivateAccess="true"))
	bool ShouldMove = false;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, meta = (AllowPrivateAccess="true"))
	bool IsFalling = false;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, meta = (AllowPrivateAccess="true"))
	bool IsCrouching = false;
};
