// Sarillo Creative Co.


#include "ProtoPlayerAnimInstance.h"

#include "Characters/Player/ProtoPlayer.h"
#include "GameFramework/CharacterMovementComponent.h"

void UProtoPlayerAnimInstance::NativeInitializeAnimation()
{
	Super::NativeInitializeAnimation();

	ProtoPlayer = Cast<AProtoPlayer>(TryGetPawnOwner());
	if (IsValid(ProtoPlayer))
	{
		PlayerMovement = ProtoPlayer->GetCharacterMovement();
	}
}

void UProtoPlayerAnimInstance::NativeUpdateAnimation(float DeltaSeconds)
{
	Super::NativeUpdateAnimation(DeltaSeconds);

	if (!IsValid(ProtoPlayer))
	{
		ProtoPlayer = Cast<AProtoPlayer>(TryGetPawnOwner());
	}

	if (!IsValid(ProtoPlayer))
	{
		return;
	}

	if (!IsValid(PlayerMovement))
	{
		PlayerMovement = ProtoPlayer->GetCharacterMovement();
	}

	Velocity = ProtoPlayer->GetVelocity();
	const FVector HorizontalVelocity(Velocity.X, Velocity.Y, 0.f);
	Speed = HorizontalVelocity.Size();
	ShouldMove = Speed > 3.f;

	const FVector ForwardVector = ProtoPlayer->GetActorForwardVector();
	const FVector RightVector = ProtoPlayer->GetActorRightVector();
	const float ForwardSpeed = FVector::DotProduct(HorizontalVelocity, ForwardVector);
	const float RightSpeed = FVector::DotProduct(HorizontalVelocity, RightVector);
	Direction = FMath::RadiansToDegrees(FMath::Atan2(RightSpeed, ForwardSpeed));

	IsFalling = IsValid(PlayerMovement) ? PlayerMovement->IsFalling() : false;
	IsStealthed = ProtoPlayer->IsStealthed();
	IsDrawing = ProtoPlayer->IsDrawingWeapon();
	IsHolstering = ProtoPlayer->IsHolsteringWeapon();
	IsReady = ProtoPlayer->IsCombatReady();
	IsAiming = ProtoPlayer->IsAiming();
	IsBlocking = ProtoPlayer->IsBlocking();
	WeaponAnimType = ProtoPlayer->GetWeaponAnimType();

	UseStealthLocomotion = IsStealthed && !IsFalling;
	UseUpperBodyCombat = ProtoPlayer->IsWeaponReadyAnimationPoseActive() && !IsFalling;
	UseUpperBodyAim = UseUpperBodyCombat && IsAiming;
	UseUpperBodyBlock = UseUpperBodyCombat && IsBlocking;
	UseUpperBodySlot = IsDrawing || IsHolstering || IsAttacking || IsReloading || IsThrowing;
	UseLowerBodyOnly = !UseUpperBodyCombat && !UseUpperBodySlot;
	UpperBodyWeaponAnimType = UseUpperBodyCombat ? WeaponAnimType : EProtoPlayerWeaponAnimType::Unarmed;

	const bool bCanUseReadyWeaponMovement = UseUpperBodyCombat && !UseStealthLocomotion;
	UseFistsMovement = bCanUseReadyWeaponMovement && WeaponAnimType == EProtoPlayerWeaponAnimType::Fists;
	UsePistolMovement = bCanUseReadyWeaponMovement && WeaponAnimType == EProtoPlayerWeaponAnimType::Pistol;
	UseRifleMovement = bCanUseReadyWeaponMovement && WeaponAnimType == EProtoPlayerWeaponAnimType::Rifle;
	UseMeleeMovement = bCanUseReadyWeaponMovement && WeaponAnimType == EProtoPlayerWeaponAnimType::OneHandedMelee;
	UseDefaultMovement = !UseFistsMovement && !UsePistolMovement && !UseRifleMovement && !UseMeleeMovement;

	UsePistolAimPose = UseUpperBodyAim && WeaponAnimType == EProtoPlayerWeaponAnimType::Pistol;
	UseRifleAimPose = UseUpperBodyAim && WeaponAnimType == EProtoPlayerWeaponAnimType::Rifle;
	UseRangedAimPose = UsePistolAimPose || UseRifleAimPose;
	UseBlockingPose = UseUpperBodyBlock
		&& (WeaponAnimType == EProtoPlayerWeaponAnimType::Fists
			|| WeaponAnimType == EProtoPlayerWeaponAnimType::OneHandedMelee);
}
