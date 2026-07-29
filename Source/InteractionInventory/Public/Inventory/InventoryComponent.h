#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "InventoryComponent.generated.h"

class UInventoryItemData;
class UInputAction;
struct FInputActionValue;

USTRUCT(BlueprintType, Blueprintable)
struct FInventoryCell
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TObjectPtr<UInventoryItemData> InventoryItem = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int32 Quantity = 0;
};

UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent), Blueprintable)
class INTERACTIONINVENTORY_API UInventoryComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UInventoryComponent();

	UPROPERTY(EditAnywhere)
	TArray<FInventoryCell> Inventory;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	int32 InventorySize = 10;

	UFUNCTION(BlueprintCallable, BlueprintPure)
	TArray<FInventoryCell> GetInventoryCells() { return Inventory; }

	UFUNCTION(BlueprintCallable, BlueprintPure)
	int32 GetInventorySize() { return InventorySize; }

	UFUNCTION(BlueprintCallable, BlueprintPure)
	bool IsInventoryEmpty() const { return Inventory.Num() == 0; }

	UFUNCTION(BlueprintCallable)
	int32 TryAddToInventory(UInventoryItemData* Item, int32 Quantity);
	
	UFUNCTION(BlueprintCallable)
	bool TryRemoveFromInventory(int32 IndexToRemove);

	void SetupInputBinding(UEnhancedInputComponent* EnhancedInputComponent);

	virtual void BeginPlay() override;

protected:
	UPROPERTY(EditAnywhere, Category ="Input")
	TObjectPtr<UInputAction> OpenInventoryAction;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category ="Interface")
	TObjectPtr<UUserWidget> InventoryWidget;

	void TryOpenInventory(const FInputActionValue& Value);
	
	UFUNCTION(BlueprintNativeEvent)
	void OpenInventory();
};
