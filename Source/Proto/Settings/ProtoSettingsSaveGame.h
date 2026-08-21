// Sarillo Creative Co.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/SaveGame.h"
#include "Settings/ProtoSettingsTypes.h"
#include "ProtoSettingsSaveGame.generated.h"

UCLASS()
class PROTO_API UProtoSettingsSaveGame : public USaveGame
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Settings")
	FProtoGameplaySettings GameplaySettings;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Settings")
	FProtoDisplaySettings DisplaySettings;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Settings")
	FProtoAudioSettings AudioSettings;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Settings")
	FProtoControlsSettings ControlsSettings;
};
