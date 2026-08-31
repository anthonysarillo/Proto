// Sarillo Creative Co.

#include "UI/PlayerMenu/ProtoStatHeader.h"

#include "Characters/ProtoCharacter.h"
#include "Characters/Components/ProtoInventoryComponent.h"
#include "Characters/Player/Core/ProtoPlayerState.h"
#include "Characters/Player/Components/ProtoProgressionComponent.h"
#include "Components/Border.h"
#include "Components/TextBlock.h"
#include "GAS/Attributes/ProtoAttributeSet.h"
#include "TimerManager.h"

void UProtoStatHeader::NativeConstruct()
{
	Super::NativeConstruct();
	RefreshStats();

	if (UWorld* World = GetWorld())
	{
		World->GetTimerManager().SetTimer(
			RefreshTimerHandle,
			this,
			&ThisClass::RefreshStats,
			FMath::Max(0.01f, RefreshRate),
			true);
	}
}

void UProtoStatHeader::NativeDestruct()
{
	if (UWorld* World = GetWorld())
	{
		World->GetTimerManager().ClearTimer(RefreshTimerHandle);
	}

	Super::NativeDestruct();
}

void UProtoStatHeader::SetOwningProtoCharacter(AProtoCharacter* NewOwningCharacter)
{
	OwningCharacter = NewOwningCharacter;
	RefreshStats();
}

void UProtoStatHeader::SetHeaderMode(EProtoStatHeaderMode NewHeaderMode)
{
	HeaderMode = NewHeaderMode;
	RefreshStats();
}

void UProtoStatHeader::SetBackpackStats(float Backpack, float BackpackMax)
{
	if (!IsValid(BackpackText))
	{
		return;
	}

	BackpackText->SetText(FText::Format(
		NSLOCTEXT("ProtoStatHeader", "BackpackFormat", "BACKPACK {0}/{1}"),
		FText::AsNumber(FMath::RoundToInt(Backpack)),
		FText::AsNumber(FMath::RoundToInt(BackpackMax))));
}

void UProtoStatHeader::SetCurrency(int32 Currency)
{
	if (!IsValid(CurrencyText))
	{
		return;
	}

	CurrencyText->SetText(FText::Format(
		NSLOCTEXT("ProtoStatHeader", "CurrencyFormat", "${0}"),
		FText::AsNumber(Currency)));
}

void UProtoStatHeader::RefreshStats()
{
	if (!IsVisible())
	{
		return;
	}

	switch (HeaderMode)
	{
	case EProtoStatHeaderMode::Attribute:
		RefreshAttributeStats();
		break;
	case EProtoStatHeaderMode::Inventory:
		RefreshInventoryStats();
		break;
	case EProtoStatHeaderMode::Info:
	case EProtoStatHeaderMode::None:
	default:
		HideAllTexts();
		break;
	}
}

void UProtoStatHeader::RefreshAttributeStats()
{
	ShowAttributeTexts();

	int32 PlayerLevel = 0;
	int32 CurrentExperience = 0;
	int32 ExperienceToNextLevel = 0;
	float Health = 0.f;
	float MaxHealth = 0.f;

	if (IsValid(OwningCharacter))
	{
		if (const UProtoAttributeSet* AttributeSet = OwningCharacter->GetAttributeSet())
		{
			Health = AttributeSet->GetHealth();
			MaxHealth = AttributeSet->GetMaxHealth();
		}

		if (const AProtoPlayerState* ProtoPlayerState = OwningCharacter->GetPlayerState<AProtoPlayerState>())
		{
			if (const UProtoProgressionComponent* ProgressionComponent = ProtoPlayerState->GetProgressionComponent())
			{
				PlayerLevel = ProgressionComponent->GetPlayerLevel();
				CurrentExperience = ProgressionComponent->GetCurrentExperience();
				ExperienceToNextLevel = ProgressionComponent->GetExperienceToNextLevel();
			}
		}
	}

	if (IsValid(LevelText))
	{
		LevelText->SetText(FText::Format(
			NSLOCTEXT("ProtoStatHeader", "LevelFormat", "LEVEL {0}"),
			FText::AsNumber(PlayerLevel)));
	}

	if (IsValid(HealthText))
	{
		HealthText->SetText(FText::Format(
			NSLOCTEXT("ProtoStatHeader", "HealthFormat", "HEALTH {0}/{1}"),
			FText::AsNumber(FMath::RoundToInt(Health)),
			FText::AsNumber(FMath::RoundToInt(MaxHealth))));
	}

	if (IsValid(ExperienceText))
	{
		ExperienceText->SetText(FText::Format(
			NSLOCTEXT("ProtoStatHeader", "ExperienceFormat", "EXPERIENCE {0}/{1}"),
			FText::AsNumber(CurrentExperience),
			FText::AsNumber(ExperienceToNextLevel)));
	}
}

void UProtoStatHeader::RefreshInventoryStats()
{
	ShowInventoryTexts();

	float Backpack = 0.f;
	float BackpackMax = 0.f;
	float DamageResistance = 0.f;
	float DamageThreshold = 0.f;
	int32 Currency = 0;

	if (IsValid(OwningCharacter))
	{
		if (const UProtoInventoryComponent* InventoryComponent = OwningCharacter->GetInventoryComponent())
		{
			Backpack = InventoryComponent->GetBackpack();
			BackpackMax = InventoryComponent->GetBackpackMax();
			Currency = InventoryComponent->GetCurrency();
		}

		if (const UProtoAttributeSet* AttributeSet = OwningCharacter->GetAttributeSet())
		{
			DamageResistance = AttributeSet->GetDamageResistance();
			DamageThreshold = AttributeSet->GetDamageThreshold();
		}
	}

	SetBackpackStats(Backpack, BackpackMax);
	SetCurrency(Currency);

	if (IsValid(DamageResistanceText))
	{
		DamageResistanceText->SetText(FText::Format(
			NSLOCTEXT("ProtoStatHeader", "DamageResistanceFormat", "DR {0}%"),
			FText::AsNumber(FMath::RoundToInt(DamageResistance * 100.f))));
	}

	if (IsValid(DamageThresholdText))
	{
		DamageThresholdText->SetText(FText::Format(
			NSLOCTEXT("ProtoStatHeader", "DamageThresholdFormat", "DT {0}"),
			FText::AsNumber(FMath::RoundToInt(DamageThreshold))));
	}
}

void UProtoStatHeader::ShowAttributeTexts()
{
	SetBorderVisibility(StatHeaderBorder, ESlateVisibility::SelfHitTestInvisible);
	SetBorderVisibility(LevelBorder, ESlateVisibility::SelfHitTestInvisible);
	SetTextVisibility(LevelText, ESlateVisibility::SelfHitTestInvisible);
	SetBorderVisibility(HealthBorder, ESlateVisibility::SelfHitTestInvisible);
	SetTextVisibility(HealthText, ESlateVisibility::SelfHitTestInvisible);
	SetBorderVisibility(ExperienceBorder, ESlateVisibility::SelfHitTestInvisible);
	SetTextVisibility(ExperienceText, ESlateVisibility::SelfHitTestInvisible);
	SetBorderVisibility(BackpackBorder, ESlateVisibility::Collapsed);
	SetTextVisibility(BackpackText, ESlateVisibility::Collapsed);
	SetBorderVisibility(DamageResistanceBorder, ESlateVisibility::Collapsed);
	SetTextVisibility(DamageResistanceText, ESlateVisibility::Collapsed);
	SetBorderVisibility(DamageThresholdBorder, ESlateVisibility::Collapsed);
	SetTextVisibility(DamageThresholdText, ESlateVisibility::Collapsed);
	SetBorderVisibility(CurrencyBorder, ESlateVisibility::Collapsed);
	SetTextVisibility(CurrencyText, ESlateVisibility::Collapsed);
}

void UProtoStatHeader::ShowInventoryTexts()
{
	SetBorderVisibility(StatHeaderBorder, ESlateVisibility::SelfHitTestInvisible);
	SetBorderVisibility(LevelBorder, ESlateVisibility::Collapsed);
	SetTextVisibility(LevelText, ESlateVisibility::Collapsed);
	SetBorderVisibility(HealthBorder, ESlateVisibility::Collapsed);
	SetTextVisibility(HealthText, ESlateVisibility::Collapsed);
	SetBorderVisibility(ExperienceBorder, ESlateVisibility::Collapsed);
	SetTextVisibility(ExperienceText, ESlateVisibility::Collapsed);
	SetBorderVisibility(BackpackBorder, ESlateVisibility::SelfHitTestInvisible);
	SetTextVisibility(BackpackText, ESlateVisibility::SelfHitTestInvisible);
	SetBorderVisibility(DamageResistanceBorder, ESlateVisibility::SelfHitTestInvisible);
	SetTextVisibility(DamageResistanceText, ESlateVisibility::SelfHitTestInvisible);
	SetBorderVisibility(DamageThresholdBorder, ESlateVisibility::SelfHitTestInvisible);
	SetTextVisibility(DamageThresholdText, ESlateVisibility::SelfHitTestInvisible);
	SetBorderVisibility(CurrencyBorder, ESlateVisibility::SelfHitTestInvisible);
	SetTextVisibility(CurrencyText, ESlateVisibility::SelfHitTestInvisible);
}

void UProtoStatHeader::HideAllTexts()
{
	SetBorderVisibility(StatHeaderBorder, ESlateVisibility::Collapsed);
	SetBorderVisibility(LevelBorder, ESlateVisibility::Collapsed);
	SetTextVisibility(LevelText, ESlateVisibility::Collapsed);
	SetBorderVisibility(HealthBorder, ESlateVisibility::Collapsed);
	SetTextVisibility(HealthText, ESlateVisibility::Collapsed);
	SetBorderVisibility(ExperienceBorder, ESlateVisibility::Collapsed);
	SetTextVisibility(ExperienceText, ESlateVisibility::Collapsed);
	SetBorderVisibility(BackpackBorder, ESlateVisibility::Collapsed);
	SetTextVisibility(BackpackText, ESlateVisibility::Collapsed);
	SetBorderVisibility(DamageResistanceBorder, ESlateVisibility::Collapsed);
	SetTextVisibility(DamageResistanceText, ESlateVisibility::Collapsed);
	SetBorderVisibility(DamageThresholdBorder, ESlateVisibility::Collapsed);
	SetTextVisibility(DamageThresholdText, ESlateVisibility::Collapsed);
	SetBorderVisibility(CurrencyBorder, ESlateVisibility::Collapsed);
	SetTextVisibility(CurrencyText, ESlateVisibility::Collapsed);
}

void UProtoStatHeader::SetTextVisibility(UTextBlock* TextBlock, ESlateVisibility NewVisibility)
{
	if (IsValid(TextBlock))
	{
		TextBlock->SetVisibility(NewVisibility);
	}
}

void UProtoStatHeader::SetBorderVisibility(UBorder* Border, ESlateVisibility NewVisibility)
{
	if (IsValid(Border))
	{
		Border->SetVisibility(NewVisibility);
	}
}
