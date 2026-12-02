// Hungg ne

#pragma once

#include "CoreMinimal.h"
#include "PaperZDCharacter.h"
#include "Enemy.generated.h"

class AHero;
/**
 * 
 */
UCLASS()
class GUNSURVIVOR_API AEnemy : public APaperZDCharacter
{
	GENERATED_BODY()
	
protected:
	virtual void BeginPlay() override;
	
private:
	/** Target Hero */
	UPROPERTY(VisibleAnywhere, Category= "Target Hero", meta = (AllowPrivateAccess = "true"))
	TWeakObjectPtr<AHero> Hero;
	
	UPROPERTY(EditDefaultsOnly, Category= "Target Hero", meta = (AllowPrivateAccess = "true"))
	TSubclassOf<AActor> HeroClass;
};
