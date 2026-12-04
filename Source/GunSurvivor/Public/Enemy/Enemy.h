// Hungg ne

#pragma once

#include "CoreMinimal.h"
#include "PaperZDCharacter.h"
#include "Enemy.generated.h"

class AHero;


UCLASS()
class GUNSURVIVOR_API AEnemy : public APaperZDCharacter
{
	GENERATED_BODY()
	
protected:
	virtual void BeginPlay() override;
	
	void FollowTarget();
	
	/** Check collision */
	void UpdateDirection(float MoveDirection);
	
public:
	virtual void Tick(float DeltaTime) override;
	
	/** Get Alive */
	bool IsStillAlive() const { return bIsAlive; }
	
	/** Die Action */
	void Die();
	
	/** Check collision */
	UFUNCTION()
	void OverlapBegin(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int OtherBodyIndex, bool FromSweep, const FHitResult& SweepResult);
	
private:
	/** Alive? */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category= "Enemy Properties", meta = (AllowPrivateAccess = "true"))
	bool bIsAlive = true;
	
	/** Target Hero */
	UPROPERTY(VisibleAnywhere, Category= "Target Hero", meta = (AllowPrivateAccess = "true"))
	TWeakObjectPtr<AHero> Hero;
	
	UPROPERTY(EditDefaultsOnly, Category= "Target Hero", meta = (AllowPrivateAccess = "true"))
	TSubclassOf<AActor> HeroClass;
	
	/** Speed */
	UPROPERTY(EditAnywhere, Category= "Speed", meta = (AllowPrivateAccess = "true"))
	float Speed = 50.f;
	
	/** Limit the character's reach */
	UPROPERTY(EditAnywhere, Category= "Limit Distance Character", meta = (AllowPrivateAccess = "true"))
	float StopDistance = 10.f;
};
