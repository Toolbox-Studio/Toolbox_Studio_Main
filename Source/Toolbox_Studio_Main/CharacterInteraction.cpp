// Fill out your copyright notice in the Description page of Project Settings.


#include "CharacterInteraction.h"

#include "PhysicsEngine/PhysicsHandleComponent.h"

// Sets default values
ACharacterInteraction::ACharacterInteraction()
{
 	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	
	PhysicsHandle = CreateDefaultSubobject<UPhysicsHandleComponent>(TEXT("PhysicsHandle"));

}

// Called when the game starts or when spawned
void ACharacterInteraction::BeginPlay()
{
	Super::BeginPlay();
}

// Called every frame
void ACharacterInteraction::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	
	if (bIsHoldingObject && PhysicsHandle)
	{
		UpdateHandleLocation();
	}

}

// Called to bind functionality to input
void ACharacterInteraction::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);
}

void ACharacterInteraction::SetMouseSensitivity(float GrabSensitivity)
{
	GrabSensitivity = 0.5f;
	MouseSensitivity = GrabSensitivity;	
}


void ACharacterInteraction::GrabObject()
{
	if (!PhysicsHandle) return;

	FVector StartLocation = GetActorLocation();
	
	FVector  ForwardVector = GetActorForwardVector();
	
	FVector EndLocation = StartLocation + (ForwardVector * MaxGrabDistance);
	
	FHitResult HitResult;
	
	FCollisionQueryParams TraceParams;
	TraceParams.AddIgnoredActor(this);
	
	bool bHitSuccess = GetWorld()->LineTraceSingleByChannel(
		HitResult,
		StartLocation,
		EndLocation,
		ECC_PhysicsBody,
		TraceParams
		);
	
	DrawDebugLine(GetWorld(),
		StartLocation, 
		EndLocation,
		FColor::Green,
		false,
		2.0f,
		0,
		2.0f
		);

	if (bHitSuccess && HitResult.GetComponent())
	{
		UPrimitiveComponent* HitComponent = HitResult.GetComponent();
		
		if (HitComponent->IsSimulatingPhysics())
		{
			bIsHoldingObject = true;
			SetMouseSensitivity(0.5f);
			PhysicsHandle->GrabComponentAtLocationWithRotation(
				HitComponent,
				NAME_None,
				HitResult.ImpactPoint,
				HitComponent->GetComponentRotation()
				);
		}
	}
}

void ACharacterInteraction::ReleaseObject()
{
	
	if (bIsHoldingObject && PhysicsHandle)
	{
		
		PhysicsHandle->ReleaseComponent();
		
		bIsHoldingObject = false;
		
		SetMouseSensitivity(1);
		
	}
}

void ACharacterInteraction::UpdateHandleLocation()
{
	if (!PhysicsHandle) return;
	
	FVector TargetHoverSpot = GetActorLocation() + (GetActorForwardVector() * HoldDistance);
	
	PhysicsHandle->SetTargetLocation(TargetHoverSpot);
}