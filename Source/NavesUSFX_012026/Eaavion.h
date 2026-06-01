// ============================================================
//  EAAvion.h  –  Enemigo Aéreo: Avión
// ============================================================
#pragma once

#include "CoreMinimal.h"
#include "EnemigoAereo.h"
#include "EAAvion.generated.h"

UCLASS(Blueprintable)
class NAVESUSFX_012026_API AEAAvion : public AEnemigoAereo
{
    GENERATED_BODY()

public:
    AEAAvion();

    /** Velocidad máxima de crucero (km/h, descriptivo) */
    UPROPERTY(Category = "Avión", EditAnywhere, BlueprintReadWrite)
    float VelocidadCrucero = 900.f;

    /** Número de motores */
    UPROPERTY(Category = "Avión", EditAnywhere, BlueprintReadWrite)
    int32 NumMotores = 2;

protected:
    virtual void ConfigurarMalla() override;
};