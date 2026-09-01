// Sarillo Creative Co.

#include "UI/Popups/ProtoLockPopup.h"

#include "Components/Button.h"
#include "Components/Image.h"
#include "Components/TextBlock.h"

void UProtoLockPopup::NativeOnInitialized()
{
	Super::NativeOnInitialized();

	if (IsValid(RotateLeftButton))
	{
		RotateLeftButton->OnClicked.AddUniqueDynamic(this, &ThisClass::HandleRotateLeftClicked);
	}

	if (IsValid(RotateRightButton))
	{
		RotateRightButton->OnClicked.AddUniqueDynamic(this, &ThisClass::HandleRotateRightClicked);
	}

	if (IsValid(AttemptButton))
	{
		AttemptButton->OnClicked.AddUniqueDynamic(this, &ThisClass::HandleAttemptClicked);
	}

	if (IsValid(CancelButton))
	{
		CancelButton->OnClicked.AddUniqueDynamic(this, &ThisClass::HandleCancelClicked);
	}
}

void UProtoLockPopup::OpenLockPopup(const FText& NewLockName, const FText& NewDifficultyText, float NewSuccessToleranceDegrees, int32 NewMaxAttempts)
{
	if (IsValid(LockNameText))
	{
		LockNameText->SetText(NewLockName);
	}

	if (IsValid(DifficultyText))
	{
		DifficultyText->SetText(NewDifficultyText);
	}

	if (IsValid(InstructionText))
	{
		InstructionText->SetText(DefaultInstructionText);
	}

	SuccessToleranceDegrees = FMath::Clamp(NewSuccessToleranceDegrees, 1.f, 90.f);
	AttemptsRemaining = FMath::Max(1, NewMaxAttempts);
	PickAngle = 0.f;
	TargetAngle = FMath::FRandRange(-80.f, 80.f);
	RefreshLockVisuals();
}

void UProtoLockPopup::SetPickAngle(float NewPickAngle)
{
	PickAngle = FMath::Clamp(NewPickAngle, -90.f, 90.f);
	RefreshLockVisuals();
}

void UProtoLockPopup::HandleRotateLeftClicked()
{
	RotatePick(-PickStepDegrees);
}

void UProtoLockPopup::HandleRotateRightClicked()
{
	RotatePick(PickStepDegrees);
}

void UProtoLockPopup::HandleAttemptClicked()
{
	if (GetAngleDifference() <= SuccessToleranceDegrees)
	{
		OnUnlocked.Broadcast();
		return;
	}

	--AttemptsRemaining;
	if (IsValid(InstructionText))
	{
		InstructionText->SetText(FailedAttemptText);
	}

	if (AttemptsRemaining <= 0)
	{
		OnCanceled.Broadcast();
	}
}

void UProtoLockPopup::HandleCancelClicked()
{
	OnCanceled.Broadcast();
}

void UProtoLockPopup::RotatePick(float DeltaDegrees)
{
	SetPickAngle(PickAngle + DeltaDegrees);
}

void UProtoLockPopup::RefreshLockVisuals()
{
	if (IsValid(PickImage))
	{
		FWidgetTransform Transform = PickImage->GetRenderTransform();
		Transform.Angle = PickAngle;
		PickImage->SetRenderTransform(Transform);
	}
}

float UProtoLockPopup::GetAngleDifference() const
{
	return FMath::Abs(FMath::FindDeltaAngleDegrees(PickAngle, TargetAngle));
}
