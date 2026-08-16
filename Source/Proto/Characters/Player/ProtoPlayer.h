// Sarillo Creative Co.

#pragma once

#include "CoreMinimal.h"
#include "Characters/ProtoCharacter.h"
#include "ProtoPlayer.generated.h"

struct FInputActionValue;
class UInputAction;
class UProtoPlayerCameraComponent;
class UProtoPlayerSpringArmComponent;

UCLASS()
class PROTO_API AProtoPlayer : public AProtoCharacter
{
	GENERATED_BODY()

public:
	AProtoPlayer();
	virtual void PostInitializeComponents() override;
	virtual void PossessedBy(AController* NewController) override;
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;
	
	bool bUsingFirstPersonView = false;
	
protected:

private:
	// Player | Components | SpringArm
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category="Proto|Player|Components", meta=(AllowPrivateAccess="true"))
	TObjectPtr<UProtoPlayerSpringArmComponent> SpringArm;
	
	// Player | Components | ThirdPersonCamera
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category="Proto|Player|Components", meta=(AllowPrivateAccess="true"))
	TObjectPtr<UProtoPlayerCameraComponent> ThirdPersonCamera;
	
	// Player | Components | FirstPersonCamera
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category="Proto|Player|Components", meta=(AllowPrivateAccess="true"))
	TObjectPtr<UProtoPlayerCameraComponent> FirstPersonCamera;
	
	void SetFirstPersonView(bool bUseFirstPersonView);
	
	// Player | Input | Default | Move
	UPROPERTY(EditDefaultsOnly, Category="Proto|Input|Default")
	TObjectPtr<UInputAction> Input_Move;
	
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
	
	// Player | Input | Default | Aim
	UPROPERTY(EditDefaultsOnly, Category="Proto|Input|Default")
	TObjectPtr<UInputAction> Input_Aim;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Misuse|Hero|Abilities|Aim", meta=(AllowPrivateAccess="true"))
	float AimingWalkSpeed = 240.f;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Misuse|Hero|Abilities|Aim", meta=(AllowPrivateAccess="true"))
	float AimingTargetArmLength = 180.f;
	
	void StartAiming();
	void StopAiming();
	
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
	
	// Player | Input | Default | Ready
	UPROPERTY(EditDefaultsOnly, Category="Proto|Input|Default")
	TObjectPtr<UInputAction> Input_Ready;
	
	UFUNCTION(BlueprintCallable, Category="Proto|Input|Default", meta=(AllowPrivateAccess="true"))
	void ToggleReady();
	
	void StartReady();
	void StopReady();
	void DrawWeapon();
	void HolsterWeapon();
	
	// Player | Input | Default | QuickSave
	UPROPERTY(EditDefaultsOnly, Category="Proto|Input|Default")
	TObjectPtr<UInputAction> Input_QuickSave;
	
	void ToggleQuickSave();
	
	

	
	
	
};
