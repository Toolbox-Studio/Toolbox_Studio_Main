// Fill out your copyright notice in the Description page of Project Settings.


#pragma once // Ensuring compiler reads header file once per build, preventing duplication errors.

#include "CoreMinimal.h" // foundational math structures, types, and core engine utilities, required for basic operations
#include "GameFramework/Character.h" // base character definition, ensuring custom c++ class can inherit the walking and jumping systems that are pre-made
#include "CharacterInteraction.generated.h" // engine generated file that links this text file to backend memory systems

class UPhysicsHandleComponent; // forward declaration (good code practice, reduces bloating), telling the compiler the handle exists without loading its massive code library just yet.

UCLASS() // macro (bridge between standard c++ and unreal editor), transforms c++ class into unreal object so that it can interact with the unreal editor, blueprints etc.
// without UCLASS(), this whole code becomes invisible in engine as it would just be read as a standard c++ file.
class TOOLBOX_STUDIO_MAIN_API ACharacterInteraction : public ACharacter // declaring class.: means 'inherits from' the engine's built-in ACharacter
{
	GENERATED_BODY() // Mandatory engine macro, required inside class to set up reflection and property tracking

public: // like in C#, publicly accessible.
	
	ACharacterInteraction(); // Constructor, a special function that runs once when this character is spawned or loaded
	
	void SetMouseSensitivity(float GrabSensitivity); //
	
	float MouseSensitivity;
	
	virtual void Tick(float DeltaTime) override; // Tick runs every frame, DeltaTime like in unity holds the exact fraction of a second the last frame took, keeping math smooth
	
	virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override; // automatically links character code up to player controller's keyboard and mouse inputs
	
	UFUNCTION(BlueprintCallable, Category = "CharacterInteraction") // turns c++ function into visually executable node in blueprints
	void GrabObject(); // function to grab specific object
	
	UFUNCTION(BlueprintCallable, Category = "CharacterInteraction") // exposes function to blueprints, can be executed when player releases F
	void ReleaseObject(); // function to drop object

protected: // Access specifier, can only be used by this class or its child blueprints
	
	virtual void BeginPlay() override; // Called when the game starts or when spawned

private: // Access specifier, this data is heavily locked down and can only be seen or changed by this file
	
	// Macro that makes physics handle visible in the BP component list
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "CharacterInteraction", meta = (AllowPrivateAccess = true))
	UPhysicsHandleComponent* PhysicsHandle; // * is a pointer, Storing memory address of the invisible spring used to grab
	
	// Macro that makes visual editable slider inside blueprint details panel
	UPROPERTY(EditAnywhere,BlueprintReadWrite, Category = "CharacterInteraction", meta = (AllowPrivateAccess = true))
	float MaxGrabDistance = 500.0f; // how many centimeters I can grab from maximum
	
	// Macro that allows designers to change distance visually without looking at c++ code
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "CharacterInteraction", meta = (AllowPrivateAccess = true))
	float HoldDistance = 300.0f; // how many centimeters object is in front of player face
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "CharacterInteraction", meta = (AllowPrivateAccess = true))
	TSubclassOf<AActor> TargetActorClass;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "CharacterInteraction", meta = (AllowPrivateAccess = true))
	bool IsColliding = false;
	
	UFUNCTION()
	void OnCapsuleBeginOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);

	UFUNCTION()
	void OnCapsuleEndOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex);
	
	bool bIsHoldingObject = false; // declared as false because player doesn't spawn in holding things.
	
	void UpdateHandleLocation(); // moves physics handle spring to follow where player faces every frame.

};
