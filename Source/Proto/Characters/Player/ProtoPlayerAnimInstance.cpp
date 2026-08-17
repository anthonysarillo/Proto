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
	WeaponAnimType = ProtoPlayer->GetWeaponAnimType();

	const bool bCanUseReadyWeaponMovement = IsReady && !IsStealthed && !IsFalling;
	UseFistsMovement = bCanUseReadyWeaponMovement && WeaponAnimType == EProtoPlayerWeaponAnimType::Fists;
	UsePistolMovement = bCanUseReadyWeaponMovement && WeaponAnimType == EProtoPlayerWeaponAnimType::Pistol;
	UseRifleMovement = bCanUseReadyWeaponMovement && WeaponAnimType == EProtoPlayerWeaponAnimType::Rifle;
	UseMeleeMovement = bCanUseReadyWeaponMovement && WeaponAnimType == EProtoPlayerWeaponAnimType::OneHandedMelee;
	UseDefaultMovement = !UseFistsMovement && !UsePistolMovement && !UseRifleMovement && !UseMeleeMovement;
}
