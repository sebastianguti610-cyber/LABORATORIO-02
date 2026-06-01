// ============================================================
//  ETCamion.h  –  Enemigo Terrestre: Camión
// ============================================================
#pragma once

#include "CoreMinimal.h"
#include "EnemigoTerrestre.h"
#include "ETCamion.generated.h"

UCLASS(Blueprintable)
class NAVESUSFX_012026_API AETCamion : public AEnemigoTerrestre
{
    GENERATED_BODY()

public:
    AETCamion();

    /** Capacidad de carga (toneladas) */
    UPROPERTY(Category = "Camión", EditAnywhere, BlueprintReadWrite)
    float CapacidadCargaTon = 5.f;

    /** ¿Transporta tropas? */
    UPROPERTY(Category = "Camión", EditAnywhere, BlueprintReadWrite)
    bool bTransportaTropas = true;

protected:
    virtual void ConfigurarMalla() override;
};