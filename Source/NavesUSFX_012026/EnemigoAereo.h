// ============================================================
//  EnemigoAereo.h  –  Enemigo de tipo AÉREO (capa intermedia)
// ============================================================
#pragma once

#include "CoreMinimal.h"
#include "Enemigo.h"
#include "EnemigoAereo.generated.h"

UCLASS(Blueprintable, Abstract)
class NAVESUSFX_012026_API AEnemigoAereo : public AEnemigo
{
    GENERATED_BODY()

public:
    AEnemigoAereo();

    /** Altura de vuelo característica de las unidades aéreas */
    UPROPERTY(Category = "Enemigo|Aereo", EditAnywhere, BlueprintReadWrite)
    float AlturaVuelo = 500.f;

    /** Indica si la unidad puede realizar maniobras de evasión */
    UPROPERTY(Category = "Enemigo|Aereo", EditAnywhere, BlueprintReadWrite)
    bool bPuedeEvadir = true;

protected:
    virtual void BeginPlay() override;
    virtual void ConfigurarMalla() override;
};