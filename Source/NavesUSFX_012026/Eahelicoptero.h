// ============================================================
//  EAHelicoptero.h  –  Enemigo Aéreo: Helicóptero
// ============================================================
#pragma once

#include "CoreMinimal.h"
#include "EnemigoAereo.h"
#include "EAHelicoptero.generated.h"

UCLASS(Blueprintable)
class NAVESUSFX_012026_API AEAHelicoptero : public AEnemigoAereo
{
    GENERATED_BODY()

public:
    AEAHelicoptero();

    /** RPM de las palas (puramente descriptivo / animación) */
    UPROPERTY(Category = "Helicóptero", EditAnywhere, BlueprintReadWrite)
    float RPMRotor = 1200.f;

    /** ¿Puede transportar tropas? */
    UPROPERTY(Category = "Helicóptero", EditAnywhere, BlueprintReadWrite)
    bool bEsDeTransporte = false;

protected:
    virtual void ConfigurarMalla() override;
};