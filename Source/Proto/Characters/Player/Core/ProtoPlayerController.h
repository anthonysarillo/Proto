// Sarillo Creative Co.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "ProtoPlayerController.generated.h"


class AProtoPlayer;
class AActor;
class UProtoContactableComponent;
class UProtoPlayerDisplay;
class UProtoPlayerMenu;
class UInputMappingContext;

UCLASS()
class PROTO_API AProtoPlayerController : public APlayerController
{
	GENERATED_BODY()
	
public:
	AProtoPlayerController();
	virtual void Tick(float DeltaSeconds) override;
	
	// PlayerDisplay
	UFUNCTION(BlueprintCallable, Category="Proto|UI|PlayerDisplay")
	void ShowPlayerDisplay();
	
	UFUNCTION(BlueprintCallable, Category="Proto|UI|PlayerDisplay")
	void HidePlayerDisplay();

	UFUNCTION(BlueprintCallable, Category="Proto|UI|GameplayPopup")
	void QueueGameplayPopupMessage(const FText& Message, float DisplayTimeOverride = -1.f);

	UFUNCTION(BlueprintCallable, Category="Proto|UI|QuestLocationPopup")
	void QueueQuestAddedPopup(const FText& QuestName, float DisplayTimeOverride = -1.f);

	UFUNCTION(BlueprintCallable, Category="Proto|UI|QuestLocationPopup")
	void QueueQuestCompletedPopup(const FText& QuestName, float DisplayTimeOverride = -1.f);

	UFUNCTION(BlueprintCallable, Category="Proto|UI|QuestLocationPopup")
	void QueueQuestFailedPopup(const FText& QuestName, float DisplayTimeOverride = -1.f);

	UFUNCTION(BlueprintCallable, Category="Proto|UI|QuestLocationPopup")
	void QueueQuestObjectivePopup(const FText& ObjectiveText, bool bCompleted, float DisplayTimeOverride = -1.f);

	UFUNCTION(BlueprintCallable, Category="Proto|UI|QuestLocationPopup")
	void QueueQuestObjectiveAdvancedPopup(const FText& ObjectiveText, bool bCompleted, const FText& NextObjectiveText, float DisplayTimeOverride = -1.f);

	UFUNCTION(BlueprintCallable, Category="Proto|UI|QuestLocationPopup")
	void QueueLocationDiscoveredPopup(const FText& LocationName, float DisplayTimeOverride = -1.f);

	// PlayerMenu
	UFUNCTION(BlueprintCallable, Category="Proto|UI|PlayerMenu")
	void TogglePlayerMenu();

	UFUNCTION(BlueprintCallable, Category="Proto|UI|PlayerMenu")
	void ShowPlayerMenu();

	UFUNCTION(BlueprintCallable, Category="Proto|UI|PlayerMenu")
	void HidePlayerMenu();

	UFUNCTION(BlueprintPure, Category="Proto|UI|PlayerMenu")
	bool IsPlayerMenuVisible() const { return bIsPlayerMenuVisible; }
	
	// Contact
	UFUNCTION(BlueprintCallable, Category="Proto|Contact")
	bool ContactActor();
	
protected:
	virtual void BeginPlay() override;
	virtual void SetupInputComponent() override;
	
private:
	// Proto | Input | MappingContexts
	UPROPERTY(EditDefaultsOnly, Category="Proto|Input|MappingContexts")
	TArray<TObjectPtr<UInputMappingContext>> ProtoContexts;
	
	// Proto | UI | PlayerDisplay
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category="Proto|UI|PlayerDisplay", meta=(AllowPrivateAccess = "true"))
	TObjectPtr<UProtoPlayerDisplay> PlayerDisplay;
	
	UPROPERTY(EditDefaultsOnly, Category="Proto|UI|PlayerDisplay", meta=(AllowPrivateAccess = "true"))
	TSubclassOf<UProtoPlayerDisplay> PlayerDisplayClass;
	
	void CreatePlayerDisplay();
	
	bool IsPlayerDisplayVisible;

	// Proto | UI | PlayerMenu
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category="Proto|UI|PlayerMenu", meta=(AllowPrivateAccess="true"))
	TObjectPtr<UProtoPlayerMenu> PlayerMenu;

	UPROPERTY(EditDefaultsOnly, Category="Proto|UI|PlayerMenu", meta=(AllowPrivateAccess="true"))
	TSubclassOf<UProtoPlayerMenu> PlayerMenuClass;

	void CreatePlayerMenu();

	bool bIsPlayerMenuVisible = false;
	
	// Proto | Contact
	TWeakObjectPtr<UProtoContactableComponent> ThisContactable;
	TWeakObjectPtr<UProtoContactableComponent> LastContactable;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Contact", meta=(AllowPrivateAccess = "true"))
	double ContactTraceLengthThirdPerson = 500.f;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Contact", meta=(AllowPrivateAccess = "true"))
	double ContactTraceLengthFirstPerson = 300.f;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Contact", meta=(AllowPrivateAccess = "true", ClampMin="0"))
	float ContactTraceRate = .05f;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Contact", meta=(AllowPrivateAccess = "true"))
	TEnumAsByte<ECollisionChannel> ContactTraceChannel;

	float LastContactTraceTime = -1000.f;
	
	void TraceForContactable();
};
