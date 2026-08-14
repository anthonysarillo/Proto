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
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category="Proto", meta = (AllowPrivateAccess="true"))
	TObjectPtr<UCharacterMovementComponent> PlayerMovement;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category="Proto", meta = (AllowPrivateAccess="true"))
	TObjectPtr<AProtoPlayer> ProtoPlayer;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category="Proto", meta = (AllowPrivateAccess="true"))
	FVector Velocity;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category="Proto", meta = (AllowPrivateAccess="true"))
	float Speed;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category="Proto", meta = (AllowPrivateAccess="true"))
	float Direction;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category="Proto", meta = (AllowPrivateAccess="true"))
	bool ShouldMove = false;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category="Proto", meta = (AllowPrivateAccess="true"))
	bool IsFalling = false;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category="Proto", meta = (AllowPrivateAccess="true"))
	bool IsCrouching = false;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category="Proto", meta = (AllowPrivateAccess="true"))
	bool IsDrawing = false;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category="Proto", meta = (AllowPrivateAccess="true"))
	bool IsHolstering = false;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category="Proto", meta = (AllowPrivateAccess="true"))
	bool IsReady = false;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category="Proto", meta = (AllowPrivateAccess="true"))
	bool IsAiming = false;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category="Proto", meta = (AllowPrivateAccess="true"))
	bool IsAttacking = false;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category="Proto", meta = (AllowPrivateAccess="true"))
	bool IsReloading = false;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category="Proto", meta = (AllowPrivateAccess="true"))
	bool IsThrowing = false;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category="Proto", meta = (AllowPrivateAccess="true"))
	bool IsPlacing = false;
};
