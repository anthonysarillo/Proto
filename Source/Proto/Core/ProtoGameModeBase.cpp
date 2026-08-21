// Sarillo Creative Co.


#include "Core/ProtoGameModeBase.h"

#include "Characters/Player/Core/ProtoPlayerController.h"
#include "Kismet/GameplayStatics.h"
#include "Subsystems/ProtoSaveSubsystem.h"

void AProtoGameModeBase::BeginPlay()
{
	Super::BeginPlay();

	UProtoSaveSubsystem* SaveSubsystem = GetGameInstance()
		? GetGameInstance()->GetSubsystem<UProtoSaveSubsystem>()
		: nullptr;
	if (!IsValid(SaveSubsystem) || !SaveSubsystem->HasPendingLoadSlot())
	{
		return;
	}

	FString PendingSlotName;
	if (!SaveSubsystem->ConsumePendingLoadSlot(PendingSlotName))
	{
		return;
	}

	AProtoPlayerController* ProtoPlayerController = Cast<AProtoPlayerController>(UGameplayStatics::GetPlayerController(this, 0));
	if (IsValid(ProtoPlayerController))
	{
		SaveSubsystem->LoadSave(ProtoPlayerController, PendingSlotName);
	}
}
