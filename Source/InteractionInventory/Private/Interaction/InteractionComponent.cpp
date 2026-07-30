#include "Interaction/InteractionComponent.h"

#include "EnhancedInputComponent.h"
#include "TestCharacter.h"
#include "Interaction/InteractionInterface.h"
#include "Camera/CameraComponent.h"
#include "Kismet/KismetSystemLibrary.h"


UInteractionComponent::UInteractionComponent()
{
	PrimaryComponentTick.bCanEverTick = true;
}

void UInteractionComponent::BeginPlay()
{
	Super::BeginPlay();
	OwnerCamera = Cast<ATestCharacter>(GetOwner())->GetFPCamera();
	ActorsToIgnore.Add(GetOwner());
}

void UInteractionComponent::SetupInputBinding(UEnhancedInputComponent* EnhancedInputComponent)
{
	if (!EnhancedInputComponent || !IsValid(InteractAction))
	{
		return;
	}

	EnhancedInputComponent->BindAction(InteractAction, ETriggerEvent::Triggered, this,
	                                   &UInteractionComponent::TryInteract);
}

void UInteractionComponent::TryInteract(const FInputActionValue& Value)
{
	if (IsValid(InteractingActor) && InteractingActor->Implements<UInteractionInterface>())
	{
		IInteractionInterface::Execute_OnInteract(HitResult.GetActor(), GetOwner());
	}
}

void UInteractionComponent::TickComponent(float DeltaTime, ELevelTick TickType,
                                          FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
	FVector Start = OwnerCamera->GetComponentLocation();
	FVector End = Start + OwnerCamera->GetForwardVector() * InteractionTraceRange;
	ETraceTypeQuery TraceChannel = UEngineTypes::ConvertToTraceType(InteractionChannel);
	UKismetSystemLibrary::LineTraceSingle(GetWorld(), Start, End, TraceChannel, false, ActorsToIgnore,
	                                      EDrawDebugTrace::ForOneFrame, HitResult, true, FColor::Red, FColor::Green,
	                                      DebugDrawTime);
	if (HitResult.bBlockingHit)
	{
		if (HitResult.GetActor()->Implements<UInteractionInterface>())
		{
			IInteractionInterface::Execute_GetInteractionText(HitResult.GetActor());
			InteractingActor = HitResult.GetActor();
		}
	}
	else
	{
		InteractingActor = nullptr;
	}
}
