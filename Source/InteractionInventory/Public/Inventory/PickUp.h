
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Interaction/InteractionInterface.h"
#include "PickUp.generated.h"

class UInventoryItemData;

UCLASS()
class INTERACTIONINVENTORY_API APickUp : public AActor, public IInteractionInterface
{
	GENERATED_BODY()

public:
	APickUp();
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "PickUp")
	TObjectPtr<UInventoryItemData> ItemDescription;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "PickUp")
	int32 Quantity = 1;
	
	//Interaction Interface
	virtual void OnInteract_Implementation(AActor* Interactor) override;
	virtual void GetInteractionText_Implementation() override;
	
protected:
	virtual void BeginPlay() override;

private:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Components", meta = (AllowPrivateAccess = "true"))
	TObjectPtr<UStaticMeshComponent> Mesh = {};
};
