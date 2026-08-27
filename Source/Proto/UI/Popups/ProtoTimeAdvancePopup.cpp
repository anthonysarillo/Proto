// Sarillo Creative Co.

#include "UI/Popups/ProtoTimeAdvancePopup.h"

#include "Components/Button.h"
#include "Components/TextBlock.h"
#include "Characters/Player/Core/ProtoPlayerController.h"
#include "Subsystems/ProtoTimeSubsystem.h"

void UProtoTimeAdvancePopup::NativeOnInitialized()
{
	Super::NativeOnInitialized();

	if (IsValid(MinusHourButton))
	{
		MinusHourButton->OnClicked.AddUniqueDynamic(this, &ThisClass::HandleMinusHourClicked);
		MinusHourButton->IsFocusable = false;
	}
	if (IsValid(PlusHourButton))
	{
		PlusHourButton->OnClicked.AddUniqueDynamic(this, &ThisClass::HandlePlusHourClicked);
		PlusHourButton->IsFocusable = false;
	}
	if (IsValid(ConfirmButton))
	{
		ConfirmButton->OnClicked.AddUniqueDynamic(this, &ThisClass::HandleConfirmClicked);
		ConfirmButton->IsFocusable = false;
	}
	if (IsValid(CancelButton))
	{
		CancelButton->OnClicked.AddUniqueDynamic(this, &ThisClass::HandleCancelClicked);
		CancelButton->IsFocusable = false;
	}
}

void UProtoTimeAdvancePopup::NativeConstruct()
{
	Super::NativeConstruct();
	RefreshPopup();
}

void UProtoTimeAdvancePopup::OpenTimeAdvancePopup(EProtoTimeAdvanceMode NewMode)
{
	Mode = NewMode;
	SetSelectedHours(MinHours);
	SetVisibility(ESlateVisibility::Visible);
}

void UProtoTimeAdvancePopup::SetSelectedHours(int32 NewSelectedHours)
{
	const int32 EffectiveMinHours = FMath::Clamp(MinHours, 1, 24);
	const int32 EffectiveMaxHours = FMath::Clamp(FMath::Max(MaxHours, EffectiveMinHours), 1, 24);
	SelectedHours = FMath::Clamp(NewSelectedHours, EffectiveMinHours, EffectiveMaxHours);
	RefreshPopup();
}

void UProtoTimeAdvancePopup::HandleMinusHourClicked()
{
	SetSelectedHours(SelectedHours - 1);
}

void UProtoTimeAdvancePopup::HandlePlusHourClicked()
{
	SetSelectedHours(SelectedHours + 1);
}

void UProtoTimeAdvancePopup::HandleConfirmClicked()
{
	AProtoPlayerController* PlayerController = Cast<AProtoPlayerController>(GetOwningPlayer());
	if (!IsValid(PlayerController))
	{
		return;
	}

	const bool bAdvancedTime = Mode == EProtoTimeAdvanceMode::Sleep
		? PlayerController->SleepHours(SelectedHours)
		: PlayerController->WaitHours(SelectedHours);
	if (bAdvancedTime)
	{
		ClosePopup();
	}
}

void UProtoTimeAdvancePopup::HandleCancelClicked()
{
	ClosePopup();
}

void UProtoTimeAdvancePopup::RefreshPopup()
{
	if (IsValid(TitleText))
	{
		TitleText->SetText(Mode == EProtoTimeAdvanceMode::Sleep ? SleepTitleText : WaitTitleText);
	}

	if (IsValid(HoursText))
	{
		HoursText->SetText(FText::Format(
			NSLOCTEXT("ProtoTimeAdvancePopup", "HoursFormat", "{0} hour(s)"),
			FText::AsNumber(SelectedHours)));
	}

	float CurrentTotalHours = 8.f;
	if (const UWorld* World = GetWorld())
	{
		if (const UProtoTimeSubsystem* TimeSubsystem = World->GetSubsystem<UProtoTimeSubsystem>())
		{
			CurrentTotalHours = TimeSubsystem->GetTotalGameHours();
		}
	}

	if (IsValid(CurrentTimeText))
	{
		CurrentTimeText->SetText(FText::Format(CurrentTimeLabelText, FormatTimeFromTotalHours(CurrentTotalHours)));
	}

	if (IsValid(ResultTimeText))
	{
		ResultTimeText->SetText(FText::Format(ResultTimeLabelText, FormatTimeFromTotalHours(CurrentTotalHours + static_cast<float>(SelectedHours))));
	}

	if (IsValid(MinusHourButton))
	{
		MinusHourButton->SetIsEnabled(SelectedHours > MinHours);
	}
	if (IsValid(PlusHourButton))
	{
		PlusHourButton->SetIsEnabled(SelectedHours < MaxHours);
	}
}

void UProtoTimeAdvancePopup::ClosePopup()
{
	SetVisibility(ESlateVisibility::Collapsed);
	OnPopupClosed.Broadcast();
}

FText UProtoTimeAdvancePopup::FormatTimeFromTotalHours(float TotalHours) const
{
	const float ClampedTotalHours = FMath::Max(0.f, TotalHours);
	const int32 GameDay = FMath::FloorToInt(ClampedTotalHours / 24.f) + 1;
	const float GameHour = FMath::Fmod(ClampedTotalHours, 24.f);
	const int32 WholeHour = FMath::FloorToInt(GameHour);
	const int32 Minute = FMath::Clamp(FMath::RoundToInt((GameHour - WholeHour) * 60.f), 0, 59);
	return FText::FromString(FString::Printf(TEXT("Day %d %02d:%02d"), GameDay, WholeHour, Minute));
}
