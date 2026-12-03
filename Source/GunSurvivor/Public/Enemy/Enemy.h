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
	
public:
	virtual void Tick(float DeltaTime) override;
	
	UFUNCTION()
	void OverlapBegin(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int OtherBodyIndex, bool FromSweep, const FHitResult& SweepResult);
	
private:
	/** Target Hero */
	UPROPERTY(VisibleAnywhere, Category= "Target Hero", meta = (AllowPrivateAccess = "true"))
	TWeakObjectPtr<AHero> Hero;
	
	UPROPERTY(EditDefaultsOnly, Category= "Target Hero", meta = (AllowPrivateAccess = "true"))
	TSubclassOf<AActor> HeroClass;
	
	/** Speed */
	UPROPERTY(EditAnywhere, Category= "Speed", meta = (AllowPrivateAccess = "true"))
	float Speed = 50.f;
};
