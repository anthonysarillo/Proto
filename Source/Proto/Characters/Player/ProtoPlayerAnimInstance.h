// Sarillo Creative Co.

#pragma once

#include "CoreMinimal.h"
#include "Animation/AnimInstance.h"
#include "Types/ProtoAnimationTypes.h"
#include "ProtoPlayerAnimInstance.generated.h"

class AProtoPlayer;
class AProtoCharacter;
class UCharacterMovementComponent;

UCLASS()
class PROTO_API UProtoPlayerAnimInstance : public UAnimInstance
{
	GENERATED_BODY()
	
public:
	virtual void NativeInitializeAnimation() override;
	virtual void NativeUpdateAnimation(float DeltaSeconds) override;
	
private:
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category="Proto|Animation|References", meta=(AllowPrivateAccess="true"))
	TObjectPtr<UCharacterMovementComponent> PlayerMovement;

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category="Proto|Animation|References", meta=(AllowPrivateAccess="true"))
	TObjectPtr<AProtoCharacter> ProtoCharacter;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category="Proto|Animation|References", meta=(AllowPrivateAccess="true"))
	TObjectPtr<AProtoPlayer> ProtoPlayer;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category="Proto|Animation|Movement", meta=(AllowPrivateAccess="true"))
	FVector Velocity;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category="Proto|Animation|Movement", meta=(AllowPrivateAccess="true"))
	float Speed = 0.f;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category="Proto|Animation|Movement", meta=(AllowPrivateAccess="true"))
	float Direction = 0.f;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category="Proto|Animation|Movement", meta=(AllowPrivateAccess="true"))
	bool ShouldMove = false;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category="Proto|Animation|Movement", meta=(AllowPrivateAccess="true"))
	bool IsFalling = false;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category="Proto|Animation|Movement", meta=(AllowPrivateAccess="true"))
	bool IsStealthed = false;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category="Proto|Animation|Combat", meta=(AllowPrivateAccess="true"))
	bool IsDrawing = false;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category="Proto|Animation|Combat", meta=(AllowPrivateAccess="true"))
	bool IsHolstering = false;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category="Proto|Animation|Combat", meta=(AllowPrivateAccess="true"))
	bool IsReady = false;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category="Proto|Animation|Combat", meta=(AllowPrivateAccess="true"))
	bool IsAiming = false;

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category="Proto|Animation|Combat", meta=(AllowPrivateAccess="true"))
	bool IsBlocking = false;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category="Proto|Animation|Combat", meta=(AllowPrivateAccess="true"))
	bool IsAttacking = false;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category="Proto|Animation|Combat", meta=(AllowPrivateAccess="true"))
	bool IsReloading = false;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category="Proto|Animation|Combat", meta=(AllowPrivateAccess="true"))
	bool IsThrowing = false;

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category="Proto|Animation|Combat", meta=(AllowPrivateAccess="true"))
	EProtoPlayerWeaponAnimType WeaponAnimType = EProtoPlayerWeaponAnimType::Unarmed;

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category="Proto|Animation|Layering", meta=(AllowPrivateAccess="true"))
	bool UseStealthLocomotion = false;

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category="Proto|Animation|Layering", meta=(AllowPrivateAccess="true"))
	bool UseFullBodyCombat = false;

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category="Proto|Animation|Layering", meta=(AllowPrivateAccess="true"))
	bool UseUpperBodyCombat = false;

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category="Proto|Animation|Layering", meta=(AllowPrivateAccess="true"))
	bool UseUpperBodyAim = false;

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category="Proto|Animation|Layering", meta=(AllowPrivateAccess="true"))
	bool UseUpperBodyBlock = false;

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category="Proto|Animation|Layering", meta=(AllowPrivateAccess="true"))
	bool UseFullBodySlot = false;

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category="Proto|Animation|Layering", meta=(AllowPrivateAccess="true"))
	bool UseUpperBodySlot = false;

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category="Proto|Animation|Layering", meta=(AllowPrivateAccess="true"))
	bool UseLowerBodyOnly = true;

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category="Proto|Animation|Layering", meta=(AllowPrivateAccess="true"))
	EProtoPlayerWeaponAnimType UpperBodyWeaponAnimType = EProtoPlayerWeaponAnimType::Unarmed;

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category="Proto|Animation|State Selection", meta=(AllowPrivateAccess="true"))
	bool UseDefaultMovement = true;

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category="Proto|Animation|State Selection", meta=(AllowPrivateAccess="true"))
	bool UseFistsMovement = false;

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category="Proto|Animation|State Selection", meta=(AllowPrivateAccess="true"))
	bool UsePistolMovement = false;

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category="Proto|Animation|State Selection", meta=(AllowPrivateAccess="true"))
	bool UseRifleMovement = false;

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category="Proto|Animation|State Selection", meta=(AllowPrivateAccess="true"))
	bool UseMeleeMovement = false;

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category="Proto|Animation|Combat State Selection", meta=(AllowPrivateAccess="true"))
	bool UsePistolAimPose = false;

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category="Proto|Animation|Combat State Selection", meta=(AllowPrivateAccess="true"))
	bool UseRifleAimPose = false;

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category="Proto|Animation|Combat State Selection", meta=(AllowPrivateAccess="true"))
	bool UseBlockingPose = false;

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category="Proto|Animation|Combat State Selection", meta=(AllowPrivateAccess="true"))
	bool UseRangedAimPose = false;
};
