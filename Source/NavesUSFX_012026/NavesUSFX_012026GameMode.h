// ============================================================
//  NavesUSFX_012026GameMode.h
//  Gestiona dos cuadrillas de enemigos mixtos.
//  La Cuadrilla 2 aparece cuando todos los de la Cuadrilla 1
//  han desaparecido (controlado por TimerHandle en cada enemigo).
// ============================================================
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "Enemigo.h"          // ECuadrilla + FOnEnemigoDead
#include "NavesUSFX_012026GameMode.generated.h"

// ─────────────────────────────────────────────────────────────
//  Estructura que describe UNA entrada del roster de cuadrilla
// ─────────────────────────────────────────────────────────────
USTRUCT(BlueprintType)
struct FCuadrillaEntry
{
    GENERATED_BODY()

    /** Clase concreta a spawnear (p.ej. AEAHelicoptero::StaticClass()) */
    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    TSubclassOf<AEnemigo> ClaseEnemigo;

    /** Posición inicial de spawn */
    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    FVector PosicionSpawn = FVector::ZeroVector;

    /** Tiempo de vida (s) sobreescribe el default de la clase */
    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    float TiempoVida = 0.f;   // 0 = usar el default de la clase

    /** Velocidad sobreescribe el default de la clase */
    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    float Velocidad = 0.f;    // 0 = usar el default de la clase
};

// ─────────────────────────────────────────────────────────────
//  GameMode
// ─────────────────────────────────────────────────────────────
UCLASS(MinimalAPI)
class ANavesUSFX_012026GameMode : public AGameModeBase
{
    GENERATED_BODY()

public:
    ANavesUSFX_012026GameMode();

    // ── Configuración de cuadrillas (editables en el Editor) ──

    /**
     * Lista de enemigos que forman la Cuadrilla 1.
     * Se spawnean al inicio del juego (BeginPlay).
     */
    UPROPERTY(Category = "Cuadrillas|Cuadrilla1",
        EditAnywhere, BlueprintReadWrite)
    TArray<FCuadrillaEntry> RosterCuadrilla1;

    /**
     * Lista de enemigos que forman la Cuadrilla 2.
     * Se spawnean SOLO cuando la Cuadrilla 1 queda a cero.
     */
    UPROPERTY(Category = "Cuadrillas|Cuadrilla2",
        EditAnywhere, BlueprintReadWrite)
    TArray<FCuadrillaEntry> RosterCuadrilla2;

    // ── Estado en tiempo de ejecución (solo lectura en editor) ──

    UPROPERTY(Category = "Cuadrillas|Estado",
        VisibleAnywhere, BlueprintReadOnly)
    int32 VivosC1 = 0;

    UPROPERTY(Category = "Cuadrillas|Estado",
        VisibleAnywhere, BlueprintReadOnly)
    int32 VivosC2 = 0;

    UPROPERTY(Category = "Cuadrillas|Estado",
        VisibleAnywhere, BlueprintReadOnly)
    bool bCuadrilla2Activa = false;

protected:
    virtual void BeginPlay() override;

private:
    // ── Lógica de spawn ────────────────────────────────────
    void SpawnearCuadrilla(const TArray<FCuadrillaEntry>& Roster,
        ECuadrilla IdCuadrilla);

    /**
     * Construye el roster por defecto cuando el array en el editor
     * está vacío, para que el juego arranque con algo visible
     * sin necesidad de configurar nada manualmente.
     */
    void InicializarRosterPorDefecto();

    // ── Callback de muerte ─────────────────────────────────
    UFUNCTION()
    void OnEnemigoMuerto(AEnemigo* EnemigoMuerto);

    // ── Listas vivas ───────────────────────────────────────
    TArray<AEnemigo*> ListaVivosC1;
    TArray<AEnemigo*> ListaVivosC2;
};