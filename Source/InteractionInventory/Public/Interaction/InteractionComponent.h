#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "CollisionQueryParams.h"
#include "InteractionComponent.generated.h"

class UCameraComponent;
class UInputAction;
struct FInputActionValue;

UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class INTERACTIONINVENTORY_API UInteractionComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UInteractionComponent();

	UPROPERTY(EditAnywhere)
	float DebugDrawTime = 5.0f;
	UPROPERTY(EditAnywhere)
	float InteractionTraceRange = 250.0f;

	UPROPERTY(EditAnywhere)
	TEnumAsByte<ECollisionChannel> InteractionChannel = ECC_Visibility;

	void SetupInputBinding(UEnhancedInputComponent* EnhancedInputComponent);

	virtual void TickComponent(float DeltaTime, ELevelTick TickType,
	                           FActorComponentTickFunction* ThisTickFunction) override;
	
	virtual void BeginPlay() override;

protected:
	UPROPERTY(EditAnywhere, Category ="Input")
	TObjectPtr<UInputAction> InteractAction;

	void TryInteract(const FInputActionValue& Value);

private:
	UPROPERTY()
	TObjectPtr<UCameraComponent> OwnerCamera = {};

	UPROPERTY()
	TArray<AActor*> ActorsToIgnore = {};

	UPROPERTY()
	FHitResult HitResult = {};

	UPROPERTY()
	TObjectPtr<AActor> InteractingActor = {};
};
