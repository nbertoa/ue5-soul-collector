#include "BirdPawn.h"

#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "GameFramework/FloatingPawnMovement.h"
#include "GameFramework/SpringArmComponent.h"

ABirdPawn::ABirdPawn() {
	PrimaryActorTick.bCanEverTick = true;

	// Capsule
	Capsule = CreateDefaultSubobject<UCapsuleComponent>(TEXT("Capsule"));
	Capsule->SetCapsuleHalfHeight(17.0f);
	Capsule->SetCapsuleRadius(17.0f);
	Capsule->SetCollisionProfileName(FName("BlockAll"));
	SetRootComponent(Capsule);

	// Mesh
	Mesh = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("Mesh"));
	Mesh->SetupAttachment(GetRootComponent());

	// Camera boom
	CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
	CameraBoom->SetupAttachment(GetRootComponent());
	CameraBoom->TargetArmLength = 300.0f;
	CameraBoom->SetRelativeRotation(FRotator(-10.0f, 0.0f, 0.0f));

	// View camera
	ViewCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("ViewCamera"));
	ViewCamera->SetupAttachment(CameraBoom);

	// Floating pawn movement
	FloatingPawnMovement = CreateDefaultSubobject<UFloatingPawnMovement>(TEXT("FloatingPawnMovement"));

	AutoPossessPlayer = EAutoReceiveInput::Player0;
	bUseControllerRotationPitch = true;
	bUseControllerRotationYaw = true;
}

void ABirdPawn::BeginPlay() {
	Super::BeginPlay();

}

void ABirdPawn::Tick(float DeltaTime) {
	Super::Tick(DeltaTime);

}

void ABirdPawn::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) {
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	check(PlayerInputComponent);
	PlayerInputComponent->BindAxis(TEXT("MoveForward"),
								   this,
								   &ThisClass::MoveForward);

	PlayerInputComponent->BindAxis(TEXT("Turn"),
								   this,
								   &ThisClass::Turn);

	PlayerInputComponent->BindAxis(TEXT("LookUp"),
								   this,
								   &ThisClass::LookUp);
}

void ABirdPawn::MoveForward(const float Value) {
	if (Value != 0.0f) {
		const FVector ForwardVec = GetActorForwardVector();
		AddMovementInput(ForwardVec,
						 Value);
	}
}

void ABirdPawn::Turn(const float Value) {
	AddControllerYawInput(Value);
}

void ABirdPawn::LookUp(const float Value) {
	AddControllerPitchInput(Value);
}