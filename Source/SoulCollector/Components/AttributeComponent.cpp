#include "AttributeComponent.h"

UAttributeComponent::UAttributeComponent() {
	PrimaryComponentTick.bCanEverTick = true;

	CurrentHealth = MaxHealth;
	CurrentStamina = MaxStamina;
}

void UAttributeComponent::BeginPlay() {
	Super::BeginPlay();	
}


void UAttributeComponent::TickComponent(float DeltaTime,
										ELevelTick TickType, 
										FActorComponentTickFunction* ThisTickFunction) {
	Super::TickComponent(DeltaTime,
						 TickType, 
						 ThisTickFunction);
}

#pragma region Health

float UAttributeComponent::GetHealthPercent() const {
	return CurrentHealth / MaxHealth;
}

void UAttributeComponent::ReceiveDamage(const float Damage) {
	CurrentHealth = FMath::Clamp(CurrentHealth - Damage, 
								 0.0f, 
								 MaxHealth);
}

bool UAttributeComponent::IsAlive() const {
	return CurrentHealth > 0.0f;
}

#pragma endregion Health

#pragma region Stamina

float UAttributeComponent::GetStaminaPercent() const {
	return CurrentStamina / MaxStamina;
}

void UAttributeComponent::RecoverHealth(const float Amount) {
	CurrentHealth = FMath::Clamp(CurrentHealth + Amount,
								 0.0f,
								 MaxHealth);
}

void UAttributeComponent::RecoverStamina(const float Amount) {
	CurrentStamina = FMath::Clamp(CurrentStamina + Amount,
								  0.0f,
								  MaxStamina);
}

void UAttributeComponent::DecrementStamina(const float Amount) {
	CurrentStamina = FMath::Clamp(CurrentStamina - Amount,
								  0.0f,
								  MaxStamina);
}

#pragma endregion Stamina

void UAttributeComponent::ReceiveGold(const int32 Count) {
	check(Count > 0);
	GoldCount += Count;
}

void UAttributeComponent::ReceiveSoul() {
	++SoulCount;
}