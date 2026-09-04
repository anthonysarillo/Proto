// Sarillo Creative Co.

#pragma once

#include "CoreMinimal.h"
#include "Characters/ProtoCharacter.h"
#include "Types/ProtoAnimationTypes.h"
#include "ProtoPlayer.generated.h"

struct FInputActionValue;
class UInputAction;
class UGameplayAbility;
class UProtoWeaponData;
class UProtoPlayerCameraComponent;
class UProtoPlayerSpringArmComponent;
class UProtoLocationComponent;
class UProtoQuestComponent;
class UProtoAppearanceComponent;
class UProtoCompassComponent;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnProtoPlayerCombatReadyChanged, bool, bNewCombatReady);

UCLASS()
class PROTO_API AProtoPlayer : public AProtoCharacter
{
	GENERATED_BODY()

public:
	AProtoPlayer();
	virtual void PostInitializeComponents() override;
	virtual void PossessedBy(AController* NewController) override;
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;
	virtual void Die(AActor* DeathInstigator = nullptr) override;
	
	bool bUsingFirstPersonView = false;

	UFUNCTION(BlueprintPure, Category="Proto|Player|Animation")
	bool IsCombatReady() const { return bCombatReady; }

	UPROPERTY(BlueprintAssignable, Category="Proto|Player|Animation")
	FOnProtoPlayerCombatReadyChanged OnCombatReadyChanged;

	UFUNCTION(BlueprintPure, Category="Proto|Player|Animation")
	bool IsWeaponReadyAnimationPoseActive() const { return bWeaponReadyAnimationPose; }

	UFUNCTION(BlueprintCallable, Category="Proto|Player|Animation")
	void SetWeaponReadyAnimationPose(bool bNewWeaponReadyAnimationPose);

	UFUNCTION(BlueprintPure, Category="Proto|Player|Animation")
	bool IsStealthed() const { return bIsCrouched; }

	UFUNCTION(BlueprintPure, Category="Proto|Player|Animation")
	bool IsAiming() const { return bIsAiming; }

	UFUNCTION(BlueprintPure, Category="Proto|Player|Animation")
	bool IsBlocking() const { return bIsBlocking; }

	UFUNCTION(BlueprintPure, Category="Proto|Player|Animation")
	bool IsDrawingWeapon() const { return bIsDrawingWeapon; }

	UFUNCTION(BlueprintPure, Category="Proto|Player|Animation")
	bool IsHolsteringWeapon() const { return bIsHolsteringWeapon; }

	UFUNCTION(BlueprintPure, Category="Proto|Player|Animation")
	bool IsThrowing() const { return bIsThrowing; }

	UFUNCTION(BlueprintCallable, Category="Proto|Player|Animation")
	void SetThrowingAnimationState(bool bNewIsThrowing, float StateTime = 0.35f);

	UFUNCTION(BlueprintPure, Category="Proto|Player|Animation")
	EProtoPlayerWeaponAnimType GetWeaponAnimType() const { return WeaponAnimType; }

	UFUNCTION(BlueprintCallable, Category="Proto|Player|Animation")
	void SetWeaponAnimType(EProtoPlayerWeaponAnimType NewWeaponAnimType);

	virtual void HandleEquippedWeaponChanged(UProtoWeaponData* NewWeaponData) override;
	virtual bool IsWeaponReadyVisualActive() const override { return bCombatReady; }
	virtual void HandleBackpackChanged(float Backpack, float BackpackMax) override;

	UFUNCTION(BlueprintCallable, Category="Proto|Player|Condition")
	void HandleConditionChanged(float NewConditionMovementSpeedMultiplier);

	UFUNCTION()
	void HandleBodyPartConditionChanged(AProtoCharacter* ChangedCharacter, EProtoBodyPart BodyPart, float NewCondition);

	UFUNCTION()
	void HandleBodyPartCrippled(AProtoCharacter* DamagedCharacter, EProtoBodyPart BodyPart, AActor* DamageSource, UProtoWeaponData* DamageWeaponData, const FProtoDamageResult& DamageResult);

	UFUNCTION(BlueprintCallable, Category="Proto|Player|Input")
	void SetGameplayInputBlocked(bool bNewGameplayInputBlocked);

	UFUNCTION(BlueprintPure, Category="Proto|Player|Input")
	bool IsGameplayInputBlocked() const { return bGameplayInputBlocked; }

	UFUNCTION(BlueprintCallable, Category="Proto|Player|Combat")
	void StartReload();

	UFUNCTION(BlueprintCallable, Category="Proto|Player|Combat")
	bool TryStartReload();

	UFUNCTION(BlueprintCallable, Category="Proto|Player|Components")
	UProtoQuestComponent* GetQuestComponent() const { return QuestComponent; }

	UFUNCTION(BlueprintCallable, Category="Proto|Player|Components")
	UProtoLocationComponent* GetLocationComponent() const { return LocationComponent; }

	UFUNCTION(BlueprintCallable, Category="Proto|Player|Components")
	UProtoAppearanceComponent* GetAppearanceComponent() const { return AppearanceComponent; }

	UFUNCTION(BlueprintCallable, Category="Proto|Player|Components")
	UProtoCompassComponent* GetCompassComponent() const { return CompassComponent; }

	UFUNCTION(BlueprintCallable, Category="Proto|Player|Components")
	UProtoPlayerCameraComponent* GetDeathCamera() const { return DeathCamera; }

	UFUNCTION(BlueprintCallable, Category="Proto|Player|Components")
	UProtoPlayerCameraComponent* GetConversationCamera() const { return ConversationCamera; }

	UFUNCTION(BlueprintCallable, Category="Proto|Player|Camera")
	void SetConversationCameraActive(bool bUseConversationCamera);

	UFUNCTION(BlueprintCallable, Category="Proto|Player|Camera")
	void RestoreGameplayCamera();
	
protected:

private:
	// Player | Components | Quest
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Proto|Player|Components", meta=(AllowPrivateAccess="true"))
	TObjectPtr<UProtoQuestComponent> QuestComponent;

	// Player | Components | Location
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Proto|Player|Components", meta=(AllowPrivateAccess="true"))
	TObjectPtr<UProtoLocationComponent> LocationComponent;

	// Player | Components | Appearance
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Proto|Player|Components", meta=(AllowPrivateAccess="true"))
	TObjectPtr<UProtoAppearanceComponent> AppearanceComponent;

	// Player | Components | Compass
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Proto|Player|Components", meta=(AllowPrivateAccess="true"))
	TObjectPtr<UProtoCompassComponent> CompassComponent;

	// Player | Components | SpringArm
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category="Proto|Player|Components", meta=(AllowPrivateAccess="true"))
	TObjectPtr<UProtoPlayerSpringArmComponent> SpringArm;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Player|SpringArm", meta=(AllowPrivateAccess="true"))
	float DefaultTargetArmLength = 300.f;
	
	// Player | Components | ThirdPersonCamera
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category="Proto|Player|Components", meta=(AllowPrivateAccess="true"))
	TObjectPtr<UProtoPlayerCameraComponent> ThirdPersonCamera;
	
	// Player | Components | FirstPersonCamera
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category="Proto|Player|Components", meta=(AllowPrivateAccess="true"))
	TObjectPtr<UProtoPlayerCameraComponent> FirstPersonCamera;

	// Player | Components | DeathCamera
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category="Proto|Player|Components", meta=(AllowPrivateAccess="true"))
	TObjectPtr<UProtoPlayerCameraComponent> DeathCamera;

	// Player | Components | ConversationCamera
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category="Proto|Player|Components", meta=(AllowPrivateAccess="true"))
	TObjectPtr<UProtoPlayerCameraComponent> ConversationCamera;
	
	void SetFirstPersonView(bool bUseFirstPersonView);
	void SetSupplementalCamerasInactive();
	void SetPlayerMeshHiddenForConversation(bool bHiddenForConversation);

	bool bConversationMeshHiddenApplied = false;
	bool bPlayerMeshWasHiddenBeforeConversation = false;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Proto|Player|Input", meta=(AllowPrivateAccess="true"))
	bool bGameplayInputBlocked = false;
	
	// Player | Input | Default | Move
	UPROPERTY(EditDefaultsOnly, Category="Proto|Input|Default")
	TObjectPtr<UInputAction> Input_Move;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Player|Movement", meta=(AllowPrivateAccess="true", ClampMin="0"))
	float DefaultWalkSpeed = 480.f;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Player|Movement", meta=(AllowPrivateAccess="true", ClampMin="0"))
	float DefaultWalkSpeedCrouched = 240.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Player|Movement", meta=(AllowPrivateAccess="true", ClampMin="0"))
	float OverBackpackWalkSpeed = 240.f;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Player|Movement", meta=(AllowPrivateAccess="true", ClampMin="0"))
	float OverBackpackWalkSpeedCrouched = 120.f;

	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category="Proto|Player|Movement", meta=(AllowPrivateAccess="true"))
	float CurrentBackpack = 0.f;

	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category="Proto|Player|Movement", meta=(AllowPrivateAccess="true"))
	float CurrentBackpackMax = 150.f;

	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category="Proto|Player|Movement", meta=(AllowPrivateAccess="true"))
	float ConditionMovementSpeedMultiplier = 1.f;

	UFUNCTION()
	void HandleEquipmentChanged();

	void RefreshMovementSpeeds();
	
	void Move(const FInputActionValue& InputActionValue);
	
	// Player | Input | Default | Look
	UPROPERTY(EditDefaultsOnly, Category="Proto|Input|Default")
	TObjectPtr<UInputAction> Input_Look;
	
	void Look(const FInputActionValue& InputActionValue);
	
	// Player | Input | Default | Jump
	UPROPERTY(EditDefaultsOnly, Category="Proto|Input|Default")
	TObjectPtr<UInputAction> Input_Jump;
	
	void StartJump();
	void StopJump();
	
	// Player | Input | Default | Stealth
	UPROPERTY(EditDefaultsOnly, Category="Proto|Input|Default")
	TObjectPtr<UInputAction> Input_Stealth;
	
	void ToggleStealth();
	
	// Player | Input | Default | Aim/Block
	UPROPERTY(EditDefaultsOnly, Category="Proto|Input|Default")
	TObjectPtr<UInputAction> Input_Aim;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Player|Aim", meta=(AllowPrivateAccess="true"))
	float AimingWalkSpeed = 240.f;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Player|Aim", meta=(AllowPrivateAccess="true"))
	float AimingTargetArmLength = 180.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Player|Block", meta=(AllowPrivateAccess="true", ClampMin="0"))
	float BlockingWalkSpeed = 180.f;

	void StartAiming();
	void StopAiming();
	void StartBlocking();
	void StopBlocking();
	bool ShouldAimInputBlock() const;
	bool ShouldAimInputWeaponAim() const;
	
	// Player | Input | Default | Contact
	UPROPERTY(EditDefaultsOnly, Category="Proto|Input|Default")
	TObjectPtr<UInputAction> Input_Contact;
	
	UFUNCTION(BlueprintCallable, Category="Proto|Input|Default", meta=(AllowPrivateAccess="true"))
	void ToggleContact();

	// Player | Input | Default | ChangeView
	UPROPERTY(EditDefaultsOnly, Category="Proto|Input|Default")
	TObjectPtr<UInputAction> Input_ChangeView;
	
	UFUNCTION(BlueprintCallable, Category="Proto|Input|Default", meta=(AllowPrivateAccess="true"))
	void ToggleChangeView();
	
	// Player | Input | Default | Ready/Reload
	UPROPERTY(EditDefaultsOnly, Category="Proto|Input|Default")
	TObjectPtr<UInputAction> Input_Ready;
	
	UFUNCTION(BlueprintCallable, Category="Proto|Input|Default", meta=(AllowPrivateAccess="true"))
	void ToggleReady();
	
	void StartReady();
	void StopReady();
	void DrawWeapon();
	void HolsterWeapon();
	void CompleteReadyHold();
	float PlayDrawHolsterMontage(bool bDrawing);
	void FinishDrawWeapon();
	void FinishHolsterWeapon();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Player|Ready", meta=(AllowPrivateAccess="true", ClampMin="0"))
	float ReadyHoldTime = 0.75f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Player|Animation", meta=(AllowPrivateAccess="true", ClampMin="0"))
	float DrawHolsterStateTime = 0.35f;

	UPROPERTY(Transient)
	FTimerHandle ReadyHoldTimerHandle;

	UPROPERTY(Transient)
	FTimerHandle DrawHolsterTimerHandle;

	UPROPERTY(Transient)
	bool bReadyHoldCompleted = false;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Proto|Player|Animation", meta=(AllowPrivateAccess="true"))
	bool bCombatReady = false;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Proto|Player|Animation", meta=(AllowPrivateAccess="true"))
	bool bWeaponReadyAnimationPose = false;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Proto|Player|Animation", meta=(AllowPrivateAccess="true"))
	bool bIsAiming = false;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Proto|Player|Animation", meta=(AllowPrivateAccess="true"))
	bool bIsBlocking = false;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Proto|Player|Animation", meta=(AllowPrivateAccess="true"))
	bool bIsDrawingWeapon = false;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Proto|Player|Animation", meta=(AllowPrivateAccess="true"))
	bool bIsHolsteringWeapon = false;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Proto|Player|Animation", meta=(AllowPrivateAccess="true"))
	bool bIsThrowing = false;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Player|Animation", meta=(AllowPrivateAccess="true"))
	EProtoPlayerWeaponAnimType WeaponAnimType = EProtoPlayerWeaponAnimType::Unarmed;
	
	// Player | Input | Default | QuickSave
	UPROPERTY(EditDefaultsOnly, Category="Proto|Input|Default")
	TObjectPtr<UInputAction> Input_QuickSave;
	
	void ToggleQuickSave();

	// Player | Input | Default | QuickSlots
	UPROPERTY(EditDefaultsOnly, Category="Proto|Input|Default")
	TObjectPtr<UInputAction> Input_QuickSlot1;

	UPROPERTY(EditDefaultsOnly, Category="Proto|Input|Default")
	TObjectPtr<UInputAction> Input_QuickSlot2;

	UPROPERTY(EditDefaultsOnly, Category="Proto|Input|Default")
	TObjectPtr<UInputAction> Input_QuickSlot3;

	UPROPERTY(EditDefaultsOnly, Category="Proto|Input|Default")
	TObjectPtr<UInputAction> Input_QuickSlot4;

	void ActivateQuickSlot(int32 SlotIndex);

	// Player | Input | Default | Wait
	UPROPERTY(EditDefaultsOnly, Category="Proto|Input|Default")
	TObjectPtr<UInputAction> Input_Wait;

	void ToggleWait();

	// Player | Input | Abilities | Attack
	UPROPERTY(EditDefaultsOnly, Category="Proto|Input|Abilities")
	TObjectPtr<UInputAction> Input_Attack;

	UPROPERTY(EditDefaultsOnly, Category="Proto|Player|Combat", meta=(AllowPrivateAccess="true"))
	TSubclassOf<UGameplayAbility> AttackAbilityClass;

	void StartAttack();
	void StopAttack();
	void TryActivateAttackAbility();
	void HandleAutomaticAttackTick();
	bool ShouldUseAutomaticFire() const;
	void EnsureAttackAbilityGranted();

	UPROPERTY(Transient)
	FTimerHandle AutomaticAttackTimerHandle;

	UPROPERTY(Transient)
	bool bAttackInputHeld = false;

	// Player | Input | Abilities | Throw
	UPROPERTY(EditDefaultsOnly, Category="Proto|Input|Abilities")
	TObjectPtr<UInputAction> Input_Throw;

	UPROPERTY(EditDefaultsOnly, Category="Proto|Player|Combat", meta=(AllowPrivateAccess="true"))
	TSubclassOf<UGameplayAbility> ThrowAbilityClass;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Player|Combat|Throw", meta=(AllowPrivateAccess="true", ClampMin="0"))
	float ThrowPreviewRefreshRate = 0.03f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Player|Combat|Throw", meta=(AllowPrivateAccess="true"))
	bool bDrawThrowPreview = true;

	void StartThrow();
	void StopThrow();
	void TryActivateThrowAbility();
	void EnsureThrowAbilityGranted();
	void UpdateThrowArcPreview();
	FVector GetThrowLaunchVelocity(const UProtoWeaponData* WeaponData) const;

	UPROPERTY(Transient)
	FTimerHandle ThrowPreviewTimerHandle;

	UPROPERTY(Transient)
	FTimerHandle ThrowAnimationStateTimerHandle;

	UPROPERTY(Transient)
	bool bThrowInputHeld = false;
	
	// Player | Input | Abilities | Reload

	UPROPERTY(EditDefaultsOnly, Category="Proto|Player|Combat", meta=(AllowPrivateAccess="true"))
	TSubclassOf<UGameplayAbility> ReloadAbilityClass;

	void EnsureReloadAbilityGranted();

	// Player | Input | UI | PlayerMenu
	UPROPERTY(EditDefaultsOnly, Category="Proto|Input|UI")
	TObjectPtr<UInputAction> Input_PlayerMenu;

	void TogglePlayerMenu();
	
	// Player | Input | UI | PauseMenu
	UPROPERTY(EditDefaultsOnly, Category="Proto|Input|UI")
	TObjectPtr<UInputAction> Input_PauseMenu;

	void TogglePauseMenu();
	
	

	
	
	

	
	
	
};
