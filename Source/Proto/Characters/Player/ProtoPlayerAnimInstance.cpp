// Sarillo Creative Co.


#include "ProtoPlayerAnimInstance.h"

#include "Characters/ProtoCharacter.h"
#include "Characters/Player/ProtoPlayer.h"
#include "GameFramework/CharacterMovementComponent.h"

void UProtoPlayerAnimInstance::NativeInitializeAnimation()
{
	Super::NativeInitializeAnimation();

	ProtoCharacter = Cast<AProtoCharacter>(TryGetPawnOwner());
	ProtoPlayer = Cast<AProtoPlayer>(ProtoCharacter);
	if (IsValid(ProtoCharacter))
	{
		PlayerMovement = ProtoCharacter->GetCharacterMovement();
	}
}

void UProtoPlayerAnimInstance::NativeUpdateAnimation(float DeltaSeconds)
{
	Super::NativeUpdateAnimation(DeltaSeconds);

	if (!IsValid(ProtoCharacter))
	{
		ProtoCharacter = Cast<AProtoCharacter>(TryGetPawnOwner());
		ProtoPlayer = Cast<AProtoPlayer>(ProtoCharacter);
	}

	if (!IsValid(ProtoCharacter))
	{
		return;
	}

	if (!IsValid(PlayerMovement))
	{
		PlayerMovement = ProtoCharacter->GetCharacterMovement();
	}

	Velocity = ProtoCharacter->GetVelocity();
	const FVector HorizontalVelocity(Velocity.X, Velocity.Y, 0.f);
	Speed = HorizontalVelocity.Size();
	ShouldMove = Speed > 3.f;

	const FVector ForwardVector = ProtoCharacter->GetActorForwardVector();
	const FVector RightVector = ProtoCharacter->GetActorRightVector();
	const float ForwardSpeed = FVector::DotProduct(HorizontalVelocity, ForwardVector);
	const float RightSpeed = FVector::DotProduct(HorizontalVelocity, RightVector);
	Direction = FMath::RadiansToDegrees(FMath::Atan2(RightSpeed, ForwardSpeed));

	IsFalling = IsValid(PlayerMovement) ? PlayerMovement->IsFalling() : false;
	if (!IsValid(ProtoPlayer))
	{
		ProtoPlayer = Cast<AProtoPlayer>(ProtoCharacter);
	}

	IsStealthed = IsValid(ProtoPlayer) ? ProtoPlayer->IsStealthed() : false;
	IsDrawing = IsValid(ProtoPlayer) ? ProtoPlayer->IsDrawingWeapon() : false;
	IsHolstering = IsValid(ProtoPlayer) ? ProtoPlayer->IsHolsteringWeapon() : false;
	IsReady = IsValid(ProtoPlayer) ? ProtoPlayer->IsCombatReady() : false;
	IsAiming = IsValid(ProtoPlayer) ? ProtoPlayer->IsAiming() : false;
	IsBlocking = IsValid(ProtoPlayer) ? ProtoPlayer->IsBlocking() : false;
	IsThrowing = IsValid(ProtoPlayer) ? ProtoPlayer->IsThrowing() : false;
	WeaponAnimType = IsValid(ProtoPlayer) ? ProtoPlayer->GetWeaponAnimType() : EProtoPlayerWeaponAnimType::Unarmed;

	const bool bWeaponReadyPoseActive = IsValid(ProtoPlayer) && ProtoPlayer->IsWeaponReadyAnimationPoseActive() && !IsFalling;
	const bool bUsesFullBodyCombat =
		WeaponAnimType == EProtoPlayerWeaponAnimType::Fists
		|| WeaponAnimType == EProtoPlayerWeaponAnimType::OneHandedMelee
		|| WeaponAnimType == EProtoPlayerWeaponAnimType::TwoHandedMelee;
	const bool bUsesUpperBodyCombat =
		WeaponAnimType == EProtoPlayerWeaponAnimType::Pistol
		|| WeaponAnimType == EProtoPlayerWeaponAnimType::Rifle
		|| WeaponAnimType == EProtoPlayerWeaponAnimType::Shotgun
		|| WeaponAnimType == EProtoPlayerWeaponAnimType::Explosive;

	const bool bAnySlotAction = IsDrawing || IsHolstering || IsAttacking || IsReloading || IsThrowing;

	UseFullBodySlot = bAnySlotAction && bUsesFullBodyCombat;
	UseUpperBodySlot = bAnySlotAction && bUsesUpperBodyCombat;
	UseFullBodyCombat = bWeaponReadyPoseActive && bUsesFullBodyCombat;
	UseStealthLocomotion = IsStealthed && !IsFalling && !UseFullBodyCombat && !UseFullBodySlot;
	UseUpperBodyCombat = bWeaponReadyPoseActive && bUsesUpperBodyCombat;
	UseUpperBodyAim = UseUpperBodyCombat && IsAiming;
	UseUpperBodyBlock = UseUpperBodyCombat && IsBlocking;
	UseLowerBodyOnly = !UseFullBodyCombat && !UseUpperBodyCombat && !UseFullBodySlot && !UseUpperBodySlot;
	UpperBodyWeaponAnimType = UseUpperBodyCombat ? WeaponAnimType : EProtoPlayerWeaponAnimType::Unarmed;

	UseFistsMovement = UseFullBodyCombat && WeaponAnimType == EProtoPlayerWeaponAnimType::Fists;
	UsePistolMovement = UseUpperBodyCombat && WeaponAnimType == EProtoPlayerWeaponAnimType::Pistol;
	UseRifleMovement = UseUpperBodyCombat && WeaponAnimType == EProtoPlayerWeaponAnimType::Rifle;
	UseMeleeMovement = UseFullBodyCombat
		&& (WeaponAnimType == EProtoPlayerWeaponAnimType::OneHandedMelee
			|| WeaponAnimType == EProtoPlayerWeaponAnimType::TwoHandedMelee);
	UseDefaultMovement = !UseFistsMovement && !UsePistolMovement && !UseRifleMovement && !UseMeleeMovement;

	UsePistolAimPose = UseUpperBodyAim && WeaponAnimType == EProtoPlayerWeaponAnimType::Pistol;
	UseRifleAimPose = UseUpperBodyAim && WeaponAnimType == EProtoPlayerWeaponAnimType::Rifle;
	UseRangedAimPose = UsePistolAimPose || UseRifleAimPose;
	UseBlockingPose = UseUpperBodyBlock
		&& (WeaponAnimType == EProtoPlayerWeaponAnimType::Fists
			|| WeaponAnimType == EProtoPlayerWeaponAnimType::OneHandedMelee);
}
