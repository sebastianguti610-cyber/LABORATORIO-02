// ============================================================
//  EnemigoAcuatico.h  –  Enemigo de tipo ACUÁTICO
// ============================================================
#pragma once

#include "CoreMinimal.h"
#include "Enemigo.h"
#include "EnemigoAcuatico.generated.h"

UCLASS(Blueprintable, Abstract)
class NAVESUSFX_012026_API AEnemigoAcuatico : public AEnemigo
{
    GENERATED_BODY()

public:
    AEnemigoAcuatico();

    /** Profundidad de operación (Z negativo = bajo el agua) */
    UPROPERTY(Category = "Enemigo|Acuatico", EditAnywhere, BlueprintReadWrite)
    float NivelAgua = -50.f;

    /** Tonelaje en toneladas (descriptivo) */
    UPROPERTY(Category = "Enemigo|Acuatico", EditAnywhere, BlueprintReadWrite)
    float Tonelaje = 10.f;

protected:
    virtual void BeginPlay() override;
    virtual void ConfigurarMalla() override;
};