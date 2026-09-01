// Sarillo Creative Co.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "ProtoLockPopup.generated.h"

class UButton;
class UImage;
class UTextBlock;

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnProtoLockPopupUnlocked);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnProtoLockPopupCanceled);

UCLASS()
class PROTO_API UProtoLockPopup : public UUserWidget
{
	GENERATED_BODY()

public:
	virtual void NativeOnInitialized() override;

	UFUNCTION(BlueprintCallable, Category="Proto|UI|Lock")
	void OpenLockPopup(const FText& NewLockName, const FText& NewDifficultyText, float NewSuccessToleranceDegrees = 12.f, int32 NewMaxAttempts = 1);

	UFUNCTION(BlueprintCallable, Category="Proto|UI|Lock")
	void SetPickAngle(float NewPickAngle);

	UPROPERTY(BlueprintAssignable, Category="Proto|UI|Lock")
	FOnProtoLockPopupUnlocked OnUnlocked;

	UPROPERTY(BlueprintAssignable, Category="Proto|UI|Lock")
	FOnProtoLockPopupCanceled OnCanceled;

private:
	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UTextBlock> LockNameText;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UTextBlock> DifficultyText;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UTextBlock> InstructionText;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UImage> LockImage;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UImage> PickImage;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UButton> RotateLeftButton;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UButton> RotateRightButton;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UButton> AttemptButton;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UButton> CancelButton;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|UI|Lock", meta=(AllowPrivateAccess="true", ClampMin="1", ClampMax="90"))
	float PickStepDegrees = 10.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|UI|Lock", meta=(AllowPrivateAccess="true", ClampMin="1", ClampMax="90"))
	float SuccessToleranceDegrees = 12.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|UI|Lock", meta=(AllowPrivateAccess="true"))
	FText DefaultInstructionText = NSLOCTEXT("ProtoLockPopup", "DefaultInstruction", "Connect the lock.");

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|UI|Lock", meta=(AllowPrivateAccess="true"))
	FText FailedAttemptText = NSLOCTEXT("ProtoLockPopup", "FailedAttempt", "Lockpick slipped.");

	float PickAngle = 0.f;
	float TargetAngle = 0.f;
	int32 AttemptsRemaining = 1;

	UFUNCTION()
	void HandleRotateLeftClicked();

	UFUNCTION()
	void HandleRotateRightClicked();

	UFUNCTION()
	void HandleAttemptClicked();

	UFUNCTION()
	void HandleCancelClicked();

	void RotatePick(float DeltaDegrees);
	void RefreshLockVisuals();
	float GetAngleDifference() const;
};
