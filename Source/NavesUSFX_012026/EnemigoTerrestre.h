// ============================================================
//  EnemigoTerrestre.h  –  Enemigo de tipo TERRESTRE
// ============================================================
#pragma once

#include "CoreMinimal.h"
#include "Enemigo.h"
#include "EnemigoTerrestre.generated.h"

UCLASS(Blueprintable, Abstract)
class NAVESUSFX_012026_API AEnemigoTerrestre : public AEnemigo
{
    GENERATED_BODY()

public:
    AEnemigoTerrestre();

    /** Indica si la unidad lleva blindaje (puede afectar daño recibido) */
    UPROPERTY(Category = "Enemigo|Terrestre", EditAnywhere, BlueprintReadWrite)
    bool bTieneBlindaje = false;

    /** Número de tripulantes (descriptivo / para lógica de puntuación) */
    UPROPERTY(Category = "Enemigo|Terrestre", EditAnywhere, BlueprintReadWrite)
    int32 NumTripulantes = 1;

protected:
    virtual void BeginPlay() override;
    virtual void ConfigurarMalla() override;
};