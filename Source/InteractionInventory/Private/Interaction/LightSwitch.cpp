#include "Interaction/LightSwitch.h"
#include "Components/LightComponent.h"
#include "Engine/SpotLight.h"


ALightSwitch::ALightSwitch()
{
	PrimaryActorTick.bCanEverTick = false;
	Mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Mesh"));
	Mesh->SetupAttachment(GetRootComponent());
}

void ALightSwitch::OnInteract_Implementation(AActor* Interactor)
{
	if ( Light->GetLightComponent()->Intensity != 5000.0f)
	{
		Light->GetLightComponent()->SetIntensity(5000.0f);
	}
	else
	{
		Light->GetLightComponent()->SetIntensity(0.f);
	}
}

void ALightSwitch::GetInteractionText_Implementation()
{
	GEngine->AddOnScreenDebugMessage(1, 1.0f, FColor::Green, "Press LMB to toggle lights");
}
