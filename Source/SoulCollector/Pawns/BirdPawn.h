#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "BirdPawn.generated.h"

UCLASS()
class SOULCOLLECTOR_API ABirdPawn : public APawn {
	GENERATED_BODY()

public:
	ABirdPawn();

	void Tick(float DeltaTime) override;

	void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

protected:
	void BeginPlay() override;

private:
	// Components

	UPROPERTY(VisibleAnywhere)
		class UCapsuleComponent* Capsule{ nullptr };

	UPROPERTY(VisibleAnywhere)
		class USkeletalMeshComponent* Mesh{ nullptr };

	UPROPERTY(VisibleAnywhere)
		class USpringArmComponent* CameraBoom{ nullptr };

	UPROPERTY(VisibleAnywhere)
		class UCameraComponent* ViewCamera{ nullptr };

	// Movement and rotation

	void MoveForward(const float Value);

	void Turn(const float Value);

	void LookUp(const float Value);

	UPROPERTY(VisibleAnywhere)
		class UFloatingPawnMovement* FloatingPawnMovement{ nullptr };
};
