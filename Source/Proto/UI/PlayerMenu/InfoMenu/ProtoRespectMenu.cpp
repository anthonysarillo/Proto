// Sarillo Creative Co.

#include "UI/PlayerMenu/InfoMenu/ProtoRespectMenu.h"

#include "Characters/Player/Components/ProtoRespectComponent.h"
#include "Components/ProgressBar.h"
#include "Components/TextBlock.h"

void UProtoRespectMenu::NativeDestruct()
{
	BindRespectComponent(nullptr);
	Super::NativeDestruct();
}

void UProtoRespectMenu::SetRespectComponent(UProtoRespectComponent* NewRespectComponent)
{
	BindRespectComponent(NewRespectComponent);
	RefreshRespect();
}

void UProtoRespectMenu::RefreshRespect()
{
	const int32 Respect = IsValid(RespectComponent) ? RespectComponent->GetRespect() : 0;
	const EProtoRespectStanding Standing = UProtoRespectComponent::GetStandingForRespect(Respect);

	if (IsValid(RespectValueText))
	{
		RespectValueText->SetText(FText::Format(
			NSLOCTEXT("ProtoRespectMenu", "RespectValueFormat", "{0} / 1000"),
			FText::AsNumber(Respect)));
	}

	if (IsValid(RespectStandingText))
	{
		RespectStandingText->SetText(UProtoRespectComponent::GetStandingText(Standing));
	}

	if (IsValid(RespectDescriptionText))
	{
		RespectDescriptionText->SetText(NSLOCTEXT(
			"ProtoRespectMenu",
			"RespectDescription",
			"Respect changes from major actions and affects how people respond to the player."));
	}

	if (IsValid(RespectProgressBar))
	{
		RespectProgressBar->SetPercent(FMath::Clamp((static_cast<float>(Respect) + 1000.f) / 2000.f, 0.f, 1.f));
	}
}

void UProtoRespectMenu::HandleRespectChanged(int32 Respect)
{
	RefreshRespect();
}

void UProtoRespectMenu::BindRespectComponent(UProtoRespectComponent* NewRespectComponent)
{
	if (RespectComponent == NewRespectComponent)
	{
		return;
	}

	if (IsValid(RespectComponent))
	{
		RespectComponent->OnRespectChanged.RemoveDynamic(this, &ThisClass::HandleRespectChanged);
	}

	RespectComponent = NewRespectComponent;

	if (IsValid(RespectComponent))
	{
		RespectComponent->OnRespectChanged.AddUniqueDynamic(this, &ThisClass::HandleRespectChanged);
	}
}
