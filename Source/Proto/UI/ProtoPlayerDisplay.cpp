// Sarillo Creative Co.


#include "ProtoPlayerDisplay.h"

#include "Characters/ProtoCharacter.h"
#include "Components/Border.h"
#include "Components/TextBlock.h"
#include "Components/WidgetSwitcher.h"
#include "UI/PlayerDisplay/ProtoEnemyHealth.h"
#include "Subsystems/ProtoSettingsSubsystem.h"
#include "UI/PlayerDisplay/ProtoEquippedWeaponDisplay.h"
#include "UI/PlayerDisplay/ProtoExperiencePopup.h"
#include "UI/PlayerDisplay/ProtoGameplayPopup.h"
#include "UI/PlayerDisplay/ProtoPlayerHealth.h"
#include "UI/PlayerDisplay/ProtoQuestLocationPopup.h"
#include "UI/PlayerDisplay/ProtoQuickSlotDisplay.h"
#include "UI/PlayerDisplay/ProtoWorldCompass.h"
#include "UI/PlayerDisplay/ProtoWorldStatusWidget.h"
#include "Characters/Player/ProtoPlayer.h"
#include "Kismet/GameplayStatics.h"
#include "TimerManager.h"

void UProtoPlayerDisplay::NativeOnInitialized()
{
	Super::NativeOnInitialized();

	if (UProtoSettingsSubsystem* SettingsSubsystem = GetGameInstance()
		? GetGameInstance()->GetSubsystem<UProtoSettingsSubsystem>()
		: nullptr)
	{
		SettingsSubsystem->OnSettingsChanged.AddUniqueDynamic(this, &ThisClass::HandleSettingsChanged);
	}

	ApplyDisplaySettings();
}

void UProtoPlayerDisplay::NativeConstruct()
{
	Super::NativeConstruct();

	RefreshGameplayHud();
	if (UWorld* World = GetWorld())
	{
		World->GetTimerManager().SetTimer(
			HudRefreshTimerHandle,
			this,
			&ThisClass::RefreshTimedGameplayHud,
			FMath::Max(0.01f, HudRefreshRate),
			true);
	}
}

void UProtoPlayerDisplay::NativeDestruct()
{
	if (UWorld* World = GetWorld())
	{
		World->GetTimerManager().ClearTimer(HudRefreshTimerHandle);
		World->GetTimerManager().ClearTimer(EnemyHealthTimerHandle);
	}

	Super::NativeDestruct();
}

void UProtoPlayerDisplay::SetOwningProtoPlayer(AProtoPlayer* NewOwningProtoPlayer)
{
	OwningProtoPlayer = NewOwningProtoPlayer;

	if (IsValid(EquippedWeaponDisplay))
	{
		EquippedWeaponDisplay->SetOwningProtoPlayer(NewOwningProtoPlayer);
	}

	if (IsValid(QuickSlotDisplay))
	{
		QuickSlotDisplay->SetOwningProtoPlayer(NewOwningProtoPlayer);
	}

	if (IsValid(PlayerHealth))
	{
		PlayerHealth->SetOwningProtoPlayer(NewOwningProtoPlayer);
	}

	RefreshGameplayHud();
}

void UProtoPlayerDisplay::RefreshGameplayHud()
{
	if (IsValid(EquippedWeaponDisplay))
	{
		EquippedWeaponDisplay->RefreshEquippedWeaponDisplay();
	}

	if (IsValid(QuickSlotDisplay))
	{
		QuickSlotDisplay->RefreshQuickSlotDisplay();
	}

	RefreshTimedGameplayHud();
}

void UProtoPlayerDisplay::RefreshTimedGameplayHud()
{
	if (GetVisibility() == ESlateVisibility::Collapsed || bCoreGameplayWidgetsHiddenForConversation)
	{
		return;
	}

	if (IsValid(WorldCompass))
	{
		if (!IsValid(OwningProtoPlayer))
		{
			OwningProtoPlayer = Cast<AProtoPlayer>(GetOwningPlayerPawn());
			if (!IsValid(OwningProtoPlayer))
			{
				OwningProtoPlayer = Cast<AProtoPlayer>(UGameplayStatics::GetPlayerPawn(this, 0));
			}
		}

		WorldCompass->RefreshCompass(IsValid(OwningProtoPlayer) ? OwningProtoPlayer->GetCompassComponent() : nullptr);
	}
}

void UProtoPlayerDisplay::ShowContactPrompt(const FText& ActionText, const FText& DisplayName, const FText& DetailText)
{
	ShowContactPromptWithActionColor(ActionText, DisplayName, DetailText, GetCurrentHudColor());
}

void UProtoPlayerDisplay::ShowContactPromptWithActionColor(
	const FText& ActionText,
	const FText& DisplayName,
	const FText& DetailText,
	FLinearColor ActionTextColor)
{
	if (bCoreGameplayWidgetsHiddenForConversation)
	{
		return;
	}

	if (bShowingEnemyHealth)
	{
		return;
	}

	if (!IsValid(ContactSwitcher) || !IsValid(ContactPromptWidget) || !IsValid(ContactActionText) ||
		!IsValid(ContactDisplayNameText) || !IsValid(ContactQuantityBorder) || !IsValid(ContactQuantityText) ||
		!IsValid(ContactDetailLeftBorder) || !IsValid(ContactDetailLeftText) ||
		!IsValid(ContactDetailRightBorder) || !IsValid(ContactDetailRightText))
	{
		return;
	}

	bShowingEnemyHealth = false;
	if (IsValid(EnemyHealthWidget))
	{
		EnemyHealthWidget->ClearEnemyCharacter();
	}

	ContactActionText->SetText(ActionText);
	ContactActionText->SetColorAndOpacity(FSlateColor(ActionTextColor));
	ContactDisplayNameText->SetText(DisplayName);
	SetContactDetailTexts(DetailText);

	ContactSwitcher->SetActiveWidget(ContactPromptWidget);
	ContactSwitcher->SetVisibility(ESlateVisibility::HitTestInvisible);
}

void UProtoPlayerDisplay::HideContactPrompt()
{
	if (!bShowingEnemyHealth)
	{
		HideContactSwitcher();
	}
}

void UProtoPlayerDisplay::ShowCombatPrompt(const FText& CombatText)
{
	(void)CombatText;

	if (bCoreGameplayWidgetsHiddenForConversation)
	{
		return;
	}

	if (!IsValid(ContactSwitcher) || !IsValid(CombatPromptWidget) || !IsValid(EnemyHealthWidget))
	{
		return;
	}

	EnemyHealthWidget->ClearEnemyCharacter();
	bShowingEnemyHealth = false;
	ContactSwitcher->SetActiveWidget(CombatPromptWidget);
	ContactSwitcher->SetVisibility(ESlateVisibility::HitTestInvisible);
}

void UProtoPlayerDisplay::ShowEnemyHealth(AProtoCharacter* EnemyCharacter)
{
	if (bCoreGameplayWidgetsHiddenForConversation)
	{
		return;
	}

	if (!IsValid(ContactSwitcher) || !IsValid(CombatPromptWidget) || !IsValid(EnemyHealthWidget) || !IsValid(EnemyCharacter))
	{
		UE_LOG(LogTemp, Warning, TEXT("ShowEnemyHealth skipped. ContactSwitcher=%s CombatPromptWidget=%s EnemyHealthWidget=%s EnemyCharacter=%s."),
			*GetNameSafe(ContactSwitcher),
			*GetNameSafe(CombatPromptWidget),
			*GetNameSafe(EnemyHealthWidget),
			*GetNameSafe(EnemyCharacter));
		return;
	}

	EnemyHealthWidget->SetEnemyCharacter(EnemyCharacter);
	bShowingEnemyHealth = true;
	LastEnemyHealthDisplayTime = GetWorld() ? GetWorld()->GetTimeSeconds() : 0.f;
	ContactSwitcher->SetActiveWidget(CombatPromptWidget);
	ContactSwitcher->SetVisibility(ESlateVisibility::HitTestInvisible);

	if (UWorld* World = GetWorld())
	{
		World->GetTimerManager().ClearTimer(EnemyHealthTimerHandle);
		if (EnemyHealthDisplayTime > 0.f)
		{
			World->GetTimerManager().SetTimer(
				EnemyHealthTimerHandle,
				this,
				&ThisClass::ClearEnemyHealthDisplay,
				EnemyHealthDisplayTime,
				false);
		}
	}
}

void UProtoPlayerDisplay::HideContactSwitcher()
{
	bShowingEnemyHealth = false;

	if (IsValid(ContactActionText))
	{
		ContactActionText->SetText(FText::GetEmpty());
	}

	if (IsValid(ContactDisplayNameText))
	{
		ContactDisplayNameText->SetText(FText::GetEmpty());
	}

	SetContactDetailVisibility(ContactDetailLeftBorder, ContactDetailLeftText, FText::GetEmpty());
	SetContactDetailVisibility(ContactDetailRightBorder, ContactDetailRightText, FText::GetEmpty());
	SetContactDetailVisibility(ContactQuantityBorder, ContactQuantityText, FText::GetEmpty());

	if (IsValid(EnemyHealthWidget))
	{
		EnemyHealthWidget->ClearEnemyCharacter();
	}

	if (IsValid(ContactSwitcher))
	{
		ContactSwitcher->SetVisibility(ESlateVisibility::Collapsed);
	}
}

void UProtoPlayerDisplay::ClearEnemyHealthDisplay()
{
	bShowingEnemyHealth = false;

	if (UWorld* World = GetWorld())
	{
		World->GetTimerManager().ClearTimer(EnemyHealthTimerHandle);
	}

	if (IsValid(EnemyHealthWidget))
	{
		EnemyHealthWidget->ClearEnemyCharacter();
	}

	if (IsValid(ContactSwitcher) && ContactSwitcher->GetActiveWidget() == CombatPromptWidget)
	{
		ContactSwitcher->SetVisibility(ESlateVisibility::Collapsed);
	}
}

void UProtoPlayerDisplay::HandleSettingsChanged()
{
	ApplyDisplaySettings();
}

void UProtoPlayerDisplay::ApplyDisplaySettings()
{
	const UProtoSettingsSubsystem* SettingsSubsystem = GetGameInstance()
		? GetGameInstance()->GetSubsystem<UProtoSettingsSubsystem>()
		: nullptr;
	const FProtoDisplaySettings DisplaySettings = IsValid(SettingsSubsystem)
		? SettingsSubsystem->GetDisplaySettings()
		: FProtoDisplaySettings();

	const FLinearColor HudColor = GetHudColor(DisplaySettings.HudColor);
	const int32 TextSize = GetTextSize(DisplaySettings.TextSize);

	SetRenderOpacity(DisplaySettings.HudOpacity);

	if (IsValid(CrosshairWidget))
	{
		CrosshairWidget->SetVisibility(DisplaySettings.bShowCrosshair ? ESlateVisibility::HitTestInvisible : ESlateVisibility::Collapsed);
	}

	ApplyCoreGameplayWidgetVisibility();

	ApplyTextBlockStyle(ContactActionText, HudColor, TextSize);
	ApplyTextBlockStyle(ContactDisplayNameText, HudColor, TextSize);
	ApplyTextBlockStyle(ContactQuantityText, HudColor, TextSize);
	ApplyTextBlockStyle(ContactDetailLeftText, HudColor, TextSize);
	ApplyTextBlockStyle(ContactDetailRightText, HudColor, TextSize);

	K2_OnDisplaySettingsApplied(DisplaySettings, HudColor);
}

void UProtoPlayerDisplay::SetCoreGameplayWidgetsHiddenForConversation(bool bHiddenForConversation)
{
	bCoreGameplayWidgetsHiddenForConversation = bHiddenForConversation;
	ApplyCoreGameplayWidgetVisibility();
}

void UProtoPlayerDisplay::SetWorldStatus(const FText& StatusText, EProtoWorldStatusType StatusType, FLinearColor StatusColor)
{
	SetWorldStatusWithStyle(StatusText, StatusType, StatusColor, FProtoWorldStatusTextStyle());
}

void UProtoPlayerDisplay::SetWorldStatusWithStyle(
	const FText& StatusText,
	EProtoWorldStatusType StatusType,
	FLinearColor StatusColor,
	const FProtoWorldStatusTextStyle& TextStyle)
{
	if (bCoreGameplayWidgetsHiddenForConversation || !IsValid(WorldStatusWidget))
	{
		return;
	}

	WorldStatusWidget->SetWorldStatusWithStyle(StatusText, StatusType, StatusColor, TextStyle);
}

void UProtoPlayerDisplay::ClearWorldStatus()
{
	if (IsValid(WorldStatusWidget))
	{
		WorldStatusWidget->ClearWorldStatus();
	}
}

void UProtoPlayerDisplay::ApplyCoreGameplayWidgetVisibility()
{
	if (bCoreGameplayWidgetsHiddenForConversation)
	{
		if (IsValid(CrosshairWidget))
		{
			CrosshairWidget->SetVisibility(ESlateVisibility::Collapsed);
		}

		if (IsValid(ContactSwitcher))
		{
			ContactSwitcher->SetVisibility(ESlateVisibility::Collapsed);
		}

		if (IsValid(PlayerHealth))
		{
			PlayerHealth->SetVisibility(ESlateVisibility::Collapsed);
		}

		if (IsValid(WorldCompass))
		{
			WorldCompass->SetVisibility(ESlateVisibility::Collapsed);
			WorldCompass->ClearCompass();
		}

		if (IsValid(EquippedWeaponDisplay))
		{
			EquippedWeaponDisplay->SetHiddenForConversation(true);
		}

		if (IsValid(QuickSlotDisplay))
		{
			QuickSlotDisplay->SetHiddenForConversation(true);
		}

		if (IsValid(WorldStatusWidget))
		{
			WorldStatusWidget->SetVisibility(ESlateVisibility::Collapsed);
		}

		return;
	}

	const UProtoSettingsSubsystem* SettingsSubsystem = GetGameInstance()
		? GetGameInstance()->GetSubsystem<UProtoSettingsSubsystem>()
		: nullptr;
	const FProtoDisplaySettings DisplaySettings = IsValid(SettingsSubsystem)
		? SettingsSubsystem->GetDisplaySettings()
		: FProtoDisplaySettings();

	if (IsValid(CrosshairWidget))
	{
		CrosshairWidget->SetVisibility(DisplaySettings.bShowCrosshair ? ESlateVisibility::HitTestInvisible : ESlateVisibility::Collapsed);
	}

	if (IsValid(PlayerHealth))
	{
		PlayerHealth->SetVisibility(ESlateVisibility::HitTestInvisible);
	}

	if (IsValid(WorldCompass))
	{
		WorldCompass->SetVisibility(ESlateVisibility::HitTestInvisible);
	}

	if (IsValid(EquippedWeaponDisplay))
	{
		EquippedWeaponDisplay->SetHiddenForConversation(false);
	}

	if (IsValid(QuickSlotDisplay))
	{
		QuickSlotDisplay->SetHiddenForConversation(false);
	}
}

FLinearColor UProtoPlayerDisplay::GetHudColor(EProtoUIColor HudColorSetting) const
{
	switch (HudColorSetting)
	{
	case EProtoUIColor::Red:
		return FLinearColor::Red;
	case EProtoUIColor::Green:
		return FLinearColor::Green;
	case EProtoUIColor::Blue:
		return FLinearColor::Blue;
	case EProtoUIColor::White:
	default:
		return FLinearColor::White;
	}
}

FLinearColor UProtoPlayerDisplay::GetCurrentHudColor() const
{
	const UProtoSettingsSubsystem* SettingsSubsystem = GetGameInstance()
		? GetGameInstance()->GetSubsystem<UProtoSettingsSubsystem>()
		: nullptr;
	const FProtoDisplaySettings DisplaySettings = IsValid(SettingsSubsystem)
		? SettingsSubsystem->GetDisplaySettings()
		: FProtoDisplaySettings();
	return GetHudColor(DisplaySettings.HudColor);
}

int32 UProtoPlayerDisplay::GetTextSize(EProtoTextSize TextSizeSetting) const
{
	switch (TextSizeSetting)
	{
	case EProtoTextSize::Small:
		return SmallTextSize;
	case EProtoTextSize::Large:
		return LargeTextSize;
	case EProtoTextSize::Medium:
	default:
		return MediumTextSize;
	}
}

void UProtoPlayerDisplay::ApplyTextBlockStyle(UTextBlock* TextBlock, FLinearColor HudColor, int32 TextSize) const
{
	if (!IsValid(TextBlock))
	{
		return;
	}

	TextBlock->SetColorAndOpacity(FSlateColor(HudColor));

	FSlateFontInfo FontInfo = TextBlock->GetFont();
	FontInfo.Size = TextSize;
	TextBlock->SetFont(FontInfo);
}

void UProtoPlayerDisplay::SetContactDetailTexts(const FText& DetailText)
{
	FText QuantityText;
	FText LeftText;
	FText RightText;
	SplitContactDetailText(DetailText, QuantityText, LeftText, RightText);

	SetContactDetailVisibility(ContactQuantityBorder, ContactQuantityText, QuantityText);
	SetContactDetailVisibility(ContactDetailLeftBorder, ContactDetailLeftText, LeftText);
	SetContactDetailVisibility(ContactDetailRightBorder, ContactDetailRightText, RightText);
}

void UProtoPlayerDisplay::SplitContactDetailText(const FText& DetailText, FText& OutQuantityText, FText& OutLeftText, FText& OutRightText)
{
	OutQuantityText = FText::GetEmpty();
	OutLeftText = FText::GetEmpty();
	OutRightText = FText::GetEmpty();

	const FString DetailString = DetailText.ToString().TrimStartAndEnd();
	if (DetailString.IsEmpty())
	{
		return;
	}

	FString LeftString;
	FString RightString;
	if (DetailString.Split(TEXT("|"), &LeftString, &RightString))
	{
		FString MiddleString;
		FString LastString;
		if (RightString.Split(TEXT("|"), &MiddleString, &LastString))
		{
			OutQuantityText = FText::FromString(LeftString.TrimStartAndEnd());
			OutLeftText = FText::FromString(MiddleString.TrimStartAndEnd());
			OutRightText = FText::FromString(LastString.TrimStartAndEnd());
			return;
		}

		OutLeftText = FText::FromString(LeftString.TrimStartAndEnd());
		OutRightText = FText::FromString(RightString.TrimStartAndEnd());
		return;
	}

	OutLeftText = DetailText;
}

void UProtoPlayerDisplay::SetContactDetailVisibility(UBorder* DetailBorder, UTextBlock* DetailTextBlock, const FText& DetailText)
{
	const ESlateVisibility DetailVisibility = DetailText.IsEmpty()
		? ESlateVisibility::Collapsed
		: ESlateVisibility::HitTestInvisible;

	if (IsValid(DetailTextBlock))
	{
		DetailTextBlock->SetText(DetailText);
		DetailTextBlock->SetVisibility(DetailVisibility);
	}

	if (IsValid(DetailBorder))
	{
		DetailBorder->SetVisibility(DetailVisibility);
	}
}

void UProtoPlayerDisplay::QueueGameplayPopupMessage(const FText& Message, float DisplayTimeOverride)
{
	if (IsValid(GameplayPopup))
	{
		GameplayPopup->QueueGameplayMessage(Message, DisplayTimeOverride);
	}
}

void UProtoPlayerDisplay::ShowExperiencePopup(
	int32 ExperienceGained,
	int32 PreviousPlayerLevel,
	int32 PreviousExperience,
	int32 PreviousExperienceRequiredForCurrentLevel,
	int32 PreviousExperienceRequiredForNextLevel,
	int32 CurrentPlayerLevel,
	int32 CurrentExperience,
	int32 ExperienceRequiredForCurrentLevel,
	int32 ExperienceRequiredForNextLevel,
	float DisplayTimeOverride)
{
	if (IsValid(ExperiencePopup))
	{
		ExperiencePopup->ShowExperiencePopup(
			ExperienceGained,
			PreviousPlayerLevel,
			PreviousExperience,
			PreviousExperienceRequiredForCurrentLevel,
			PreviousExperienceRequiredForNextLevel,
			CurrentPlayerLevel,
			CurrentExperience,
			ExperienceRequiredForCurrentLevel,
			ExperienceRequiredForNextLevel,
			DisplayTimeOverride);
	}
}

void UProtoPlayerDisplay::QueueQuestAddedPopup(const FText& QuestName, float DisplayTimeOverride)
{
	if (IsValid(QuestLocationPopup))
	{
		QuestLocationPopup->QueueQuestAdded(QuestName, DisplayTimeOverride);
	}
}

void UProtoPlayerDisplay::QueueQuestCompletedPopup(const FText& QuestName, float DisplayTimeOverride)
{
	if (IsValid(QuestLocationPopup))
	{
		QuestLocationPopup->QueueQuestCompleted(QuestName, DisplayTimeOverride);
	}
}

void UProtoPlayerDisplay::QueueQuestFailedPopup(const FText& QuestName, float DisplayTimeOverride)
{
	if (IsValid(QuestLocationPopup))
	{
		QuestLocationPopup->QueueQuestFailed(QuestName, DisplayTimeOverride);
	}
}

void UProtoPlayerDisplay::QueueQuestObjectivePopup(const FText& ObjectiveText, bool bCompleted, float DisplayTimeOverride)
{
	if (IsValid(QuestLocationPopup))
	{
		QuestLocationPopup->QueueQuestObjective(ObjectiveText, bCompleted, DisplayTimeOverride);
	}
}

void UProtoPlayerDisplay::QueueQuestObjectiveAdvancedPopup(const FText& ObjectiveText, bool bCompleted, const FText& NextObjectiveText, float DisplayTimeOverride)
{
	if (IsValid(QuestLocationPopup))
	{
		QuestLocationPopup->QueueQuestObjectiveAdvanced(ObjectiveText, bCompleted, NextObjectiveText, DisplayTimeOverride);
	}
}

void UProtoPlayerDisplay::QueueLocationDiscoveredPopup(const FText& LocationName, float DisplayTimeOverride)
{
	if (IsValid(QuestLocationPopup))
	{
		QuestLocationPopup->QueueLocationDiscovered(LocationName, DisplayTimeOverride);
	}
}
