// Sarillo Creative Co.

#include "UI/PlayerMenu/AttributeMenu/ProtoBodyConditionMenu.h"

#include "Characters/Components/ProtoInventoryComponent.h"
#include "Characters/Player/Core/ProtoPlayerController.h"
#include "Characters/ProtoCharacter.h"
#include "Components/PanelSlot.h"
#include "Components/ScrollBox.h"
#include "Components/ScrollBoxSlot.h"
#include "Data/Items/ProtoProvisionData.h"
#include "UI/PlayerMenu/AttributeMenu/ProtoBodyConditionEntry.h"
#include "UI/Popups/ProtoBodyPartHealPopup.h"

namespace
{
	static constexpr EProtoBodyPart BodyConditionMenuParts[] =
	{
		EProtoBodyPart::Head,
		EProtoBodyPart::Torso,
		EProtoBodyPart::LeftArm,
		EProtoBodyPart::RightArm,
		EProtoBodyPart::LeftLeg,
		EProtoBodyPart::RightLeg
	};
}

void UProtoBodyConditionMenu::NativeConstruct()
{
	Super::NativeConstruct();

	RefreshBodyPartValues();
}

void UProtoBodyConditionMenu::NativeDestruct()
{
	UnbindObservedCharacter();

	if (IsValid(ActiveBodyPartHealPopup))
	{
		ActiveBodyPartHealPopup->RemoveFromParent();
		ActiveBodyPartHealPopup = nullptr;
	}

	Super::NativeDestruct();
}

void UProtoBodyConditionMenu::SetObservedCharacter(AProtoCharacter* NewObservedCharacter)
{
	if (ObservedCharacter == NewObservedCharacter)
	{
		return;
	}

	UnbindObservedCharacter();
	ObservedCharacter = NewObservedCharacter;

	if (IsValid(ObservedCharacter))
	{
		ObservedCharacter->OnBodyPartConditionChanged.AddUniqueDynamic(this, &ThisClass::HandleObservedBodyPartConditionChanged);
	}

	RefreshBodyPartValues();
}

void UProtoBodyConditionMenu::RefreshBodyPartValues()
{
	if (!IsValid(BodyPartsScrollBox))
	{
		return;
	}

	BodyPartsScrollBox->ClearChildren();

	for (const EProtoBodyPart BodyPart : BodyConditionMenuParts)
	{
		AddBodyPartEntry(BodyPart);
	}
}

void UProtoBodyConditionMenu::HandleObservedBodyPartConditionChanged(AProtoCharacter* DamagedCharacter, EProtoBodyPart BodyPart, float NewCondition)
{
	if (DamagedCharacter == ObservedCharacter)
	{
		RefreshBodyPartValues();
	}
}

void UProtoBodyConditionMenu::HandleBodyPartRightClicked(EProtoBodyPart BodyPart)
{
	ShowBodyPartHealPopup(BodyPart);
}

void UProtoBodyConditionMenu::HandleHealWithFirstAidKit()
{
	UProtoInventoryComponent* InventoryComponent = GetObservedInventoryComponent();
	if (IsValid(InventoryComponent) && InventoryComponent->UseFirstAidKitOnBodyPart(PendingHealBodyPart))
	{
		RefreshBodyPartValues();
	}
	else
	{
		QueueBodyConditionMessage(NSLOCTEXT("ProtoBodyConditionMenu", "NoFirstAidKitForBodyPart", "No First Aid Kit can heal that body part."));
	}

	PendingHealBodyPart = EProtoBodyPart::None;
	ActiveBodyPartHealPopup = nullptr;
}

void UProtoBodyConditionMenu::HandleHealWithMender()
{
	UProtoInventoryComponent* InventoryComponent = GetObservedInventoryComponent();
	if (IsValid(InventoryComponent) && InventoryComponent->UseBodyMenderOnBodyPart(PendingHealBodyPart))
	{
		RefreshBodyPartValues();
	}
	else
	{
		QueueBodyConditionMessage(NSLOCTEXT("ProtoBodyConditionMenu", "NoBodyMenderForBodyPart", "No Body Mender can heal body condition."));
	}

	PendingHealBodyPart = EProtoBodyPart::None;
	ActiveBodyPartHealPopup = nullptr;
}

void UProtoBodyConditionMenu::HandleHealCanceled()
{
	PendingHealBodyPart = EProtoBodyPart::None;
	ActiveBodyPartHealPopup = nullptr;
}

FText UProtoBodyConditionMenu::MakeBodyPartDisplayText(EProtoBodyPart BodyPart) const
{
	const FText BodyPartName = AProtoCharacter::GetBodyPartDisplayName(BodyPart);
	if (!IsValid(ObservedCharacter))
	{
		return FText::Format(
			NSLOCTEXT("ProtoBodyConditionMenu", "BodyPartMissingCharacterFormat", "{0} 0/0"),
			BodyPartName);
	}

	const int32 Condition = FMath::RoundToInt(ObservedCharacter->GetBodyPartCondition(BodyPart));
	const int32 MaxCondition = FMath::Max(1, FMath::RoundToInt(ObservedCharacter->GetMaxBodyPartCondition()));
	if (ObservedCharacter->IsBodyPartCrippled(BodyPart))
	{
		return FText::Format(
			NSLOCTEXT("ProtoBodyConditionMenu", "BodyPartCrippledFormat", "{0} {1}/{2} CRIPPLED"),
			BodyPartName,
			FText::AsNumber(Condition),
			FText::AsNumber(MaxCondition));
	}

	return FText::Format(
		NSLOCTEXT("ProtoBodyConditionMenu", "BodyPartConditionFormat", "{0} {1}/{2}"),
		BodyPartName,
		FText::AsNumber(Condition),
		FText::AsNumber(MaxCondition));
}

void UProtoBodyConditionMenu::AddBodyPartEntry(EProtoBodyPart BodyPart)
{
	if (!IsValid(BodyPartsScrollBox) || !BodyConditionEntryClass)
	{
		return;
	}

	UProtoBodyConditionEntry* BodyPartEntry = CreateWidget<UProtoBodyConditionEntry>(GetOwningPlayer(), BodyConditionEntryClass);
	if (!IsValid(BodyPartEntry))
	{
		return;
	}

	BodyPartEntry->SetBodyPart(BodyPart, MakeBodyPartDisplayText(BodyPart));
	BodyPartEntry->OnBodyPartRightClicked.AddUniqueDynamic(this, &ThisClass::HandleBodyPartRightClicked);

	UPanelSlot* PanelSlot = BodyPartsScrollBox->AddChild(BodyPartEntry);
	if (UScrollBoxSlot* ScrollBoxSlot = Cast<UScrollBoxSlot>(PanelSlot))
	{
		ScrollBoxSlot->SetPadding(BodyPartEntryPadding);
		ScrollBoxSlot->SetHorizontalAlignment(BodyPartEntryHorizontalAlignment);
		ScrollBoxSlot->SetVerticalAlignment(BodyPartEntryVerticalAlignment);
	}
}

void UProtoBodyConditionMenu::ShowBodyPartHealPopup(EProtoBodyPart BodyPart)
{
	if (BodyPart == EProtoBodyPart::None || !IsValid(ObservedCharacter))
	{
		return;
	}

	if (ObservedCharacter->GetBodyPartCondition(BodyPart) >= ObservedCharacter->GetMaxBodyPartCondition())
	{
		QueueBodyConditionMessage(NSLOCTEXT("ProtoBodyConditionMenu", "BodyPartAlreadyFull", "That body part is already fully healed."));
		return;
	}

	UProtoInventoryComponent* InventoryComponent = GetObservedInventoryComponent();
	const bool bCanUseFirstAidKit = IsValid(InventoryComponent) && IsValid(InventoryComponent->FindFirstAidKitForBodyPart(BodyPart));
	const bool bCanUseMender = IsValid(InventoryComponent) && IsValid(InventoryComponent->FindBodyMenderProvision());
	if (!bCanUseFirstAidKit && !bCanUseMender)
	{
		QueueBodyConditionMessage(NSLOCTEXT("ProtoBodyConditionMenu", "NoBodyHealingProvision", "No provision can heal that body part."));
		return;
	}

	if (!BodyPartHealPopupClass)
	{
		return;
	}

	if (IsValid(ActiveBodyPartHealPopup))
	{
		ActiveBodyPartHealPopup->RemoveFromParent();
	}

	PendingHealBodyPart = BodyPart;
	ActiveBodyPartHealPopup = CreateWidget<UProtoBodyPartHealPopup>(GetOwningPlayer(), BodyPartHealPopupClass);
	if (!IsValid(ActiveBodyPartHealPopup))
	{
		PendingHealBodyPart = EProtoBodyPart::None;
		return;
	}

	ActiveBodyPartHealPopup->ConfigurePopup(bCanUseFirstAidKit, bCanUseMender);
	ActiveBodyPartHealPopup->OnFirstAidKitSelected.AddUniqueDynamic(this, &ThisClass::HandleHealWithFirstAidKit);
	ActiveBodyPartHealPopup->OnMenderSelected.AddUniqueDynamic(this, &ThisClass::HandleHealWithMender);
	ActiveBodyPartHealPopup->OnCanceledSelected.AddUniqueDynamic(this, &ThisClass::HandleHealCanceled);
	ActiveBodyPartHealPopup->AddToViewport(100);
}

UProtoInventoryComponent* UProtoBodyConditionMenu::GetObservedInventoryComponent() const
{
	return IsValid(ObservedCharacter) ? ObservedCharacter->GetInventoryComponent() : nullptr;
}

void UProtoBodyConditionMenu::QueueBodyConditionMessage(const FText& Message) const
{
	if (Message.IsEmpty())
	{
		return;
	}

	if (AProtoPlayerController* ProtoPlayerController = Cast<AProtoPlayerController>(GetOwningPlayer()))
	{
		ProtoPlayerController->QueueGameplayPopupMessage(Message);
	}
}

void UProtoBodyConditionMenu::UnbindObservedCharacter()
{
	if (IsValid(ObservedCharacter))
	{
		ObservedCharacter->OnBodyPartConditionChanged.RemoveDynamic(this, &ThisClass::HandleObservedBodyPartConditionChanged);
	}
}
