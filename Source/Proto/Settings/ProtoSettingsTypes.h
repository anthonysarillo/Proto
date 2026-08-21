// Sarillo Creative Co.

#pragma once

#include "CoreMinimal.h"
#include "ProtoSettingsTypes.generated.h"

UENUM(BlueprintType)
enum class EProtoUIColor : uint8
{
	White,
	Red,
	Green,
	Blue
};

UENUM(BlueprintType)
enum class EProtoTextSize : uint8
{
	Small,
	Medium,
	Large
};

USTRUCT(BlueprintType)
struct FProtoGameplaySettings
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Settings|Gameplay")
	bool bSaveOnSleep = true;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Settings|Gameplay")
	bool bSaveOnWait = true;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Settings|Gameplay")
	bool bSaveOnTravel = true;
};

USTRUCT(BlueprintType)
struct FProtoDisplaySettings
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Settings|Display", meta=(ClampMin="0.0", ClampMax="1.0"))
	float Brightness = 0.5f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Settings|Display", meta=(ClampMin="0.0", ClampMax="1.0"))
	float HudOpacity = 1.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Settings|Display")
	EProtoUIColor HudColor = EProtoUIColor::White;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Settings|Display")
	EProtoUIColor MenuColor = EProtoUIColor::White;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Settings|Display")
	EProtoTextSize TextSize = EProtoTextSize::Medium;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Settings|Display")
	bool bShowCrosshair = true;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Settings|Display")
	bool bConversationSubtitles = true;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Settings|Display")
	bool bGeneralSubtitles = true;
};

USTRUCT(BlueprintType)
struct FProtoAudioSettings
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Settings|Audio", meta=(ClampMin="0.0", ClampMax="1.0"))
	float MasterVolume = 1.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Settings|Audio", meta=(ClampMin="0.0", ClampMax="1.0"))
	float MusicVolume = 1.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Settings|Audio", meta=(ClampMin="0.0", ClampMax="1.0"))
	float FootstepsVolume = 1.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Settings|Audio", meta=(ClampMin="0.0", ClampMax="1.0"))
	float VoiceVolume = 1.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Settings|Audio", meta=(ClampMin="0.0", ClampMax="1.0"))
	float EffectsVolume = 1.f;
};

USTRUCT(BlueprintType)
struct FProtoControlsSettings
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Settings|Controls")
	bool bInvertY = false;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Settings|Controls", meta=(ClampMin="0.1", ClampMax="10.0"))
	float MouseSensitivity = 1.f;
};
