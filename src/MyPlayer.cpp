#include "ScriptMgr.h"
#include "Player.h"
#include "GameObject.h"
#include "Chat.h"
#include "Map.h"
#include "UpdateFields.h"
#include "Log.h"

enum RestTentData
{
    ITEM_TENT_ID   = 60000,
    GO_TENT_ID     = 60001,
    TENT_DURATION  = 300
};


class item_rest_tent : public ItemScript
{
public:
    item_rest_tent() : ItemScript("item_rest_tent") { }

    bool OnUse(Player* player, Item* item, SpellCastTargets const& /*targets*/) override
    {
        ChatHandler chat(player->GetSession());

        // ── Paso 1: Confirmación de que OnUse fue llamado ──────────────────
        chat.PSendSysMessage("|cff00CCFF[RestTent]|r Usando tienda... (item {})", item->GetEntry());
        LOG_INFO("module", "[RestTent] OnUse() llamado. Jugador='{}' item={}", player->GetName(), item->GetEntry());

        // ── Paso 2: Verificar que el GO template existe en BD ──────────────
        if (!sObjectMgr->GetGameObjectTemplate(GO_TENT_ID))
        {
            chat.PSendSysMessage("|cffFF0000[RestTent] ERROR:|r gameobject_template entry={} no existe en la BD. "
                "Ejecuta el SQL del modulo y reinicia el servidor.", GO_TENT_ID);
            LOG_ERROR("module", "[RestTent] FALLO: gameobject_template {} no existe.", GO_TENT_ID);
            return true;
        }
        chat.PSendSysMessage("|cff00FF00[RestTent]|r GO template {} encontrado OK.", GO_TENT_ID);

        // ── Paso 3: Calcular posicion de spawn ─────────────────────────────
        float x, y, z;
        player->GetClosePoint(x, y, z, 2.0f);
        chat.PSendSysMessage("|cff00CCFF[RestTent]|r Spawn en map={} ({:.1f}, {:.1f}, {:.1f})",
            player->GetMapId(), x, y, z);
        LOG_INFO("module", "[RestTent] Posicion: map={} x={:.2f} y={:.2f} z={:.2f}", player->GetMapId(), x, y, z);

        // ── Paso 4: Invocar el GameObject ──────────────────────────────────
        chat.PSendSysMessage("|cff00CCFF[RestTent]|r Invocando GO...");
        GameObject* go = player->SummonGameObject(
            GO_TENT_ID, x, y, z, player->GetOrientation(),
            0, 0, 0, 0, TENT_DURATION);

        if (!go)
        {
            chat.PSendSysMessage("|cffFF0000[RestTent] ERROR:|r SummonGameObject retorno nullptr. "
                "Posibles causas: template invalido, mapa no acepta spawns dinamicos, o z incorrecta.");
            LOG_ERROR("module", "[RestTent] FALLO: SummonGameObject retorno nullptr.");
            return true;
        }
        chat.PSendSysMessage("|cff00FF00[RestTent]|r Tienda invocada! GUID={} pos=({:.1f},{:.1f},{:.1f})",
            go->GetGUID().GetCounter(), go->GetPositionX(), go->GetPositionY(), go->GetPositionZ());
        LOG_INFO("module", "[RestTent] GO spawneado. GUID={}", go->GetGUID().ToString());

        // ── Paso 5: Mensaje final y destruir item ──────────────────────────
        chat.PSendSysMessage("|cffFFD700Has montado la tienda.|r ¡Hora de descansar!");

        LOG_INFO("module", "[RestTent] Destruyendo item {}.", ITEM_TENT_ID);
        player->DestroyItemCount(ITEM_TENT_ID, 1, true);

        chat.PSendSysMessage("|cff00FF00[RestTent]|r Listo.");
        LOG_INFO("module", "[RestTent] OnUse() completado OK.");
        return true;
    }
};

class go_rest_tent : public GameObjectScript
{
public:
    go_rest_tent() : GameObjectScript("go_rest_tent") { }

    void OnUpdate(GameObject* go, uint32 diff) override
    {
        LOG_DEBUG("module", "[RestTent] go_rest_tent::OnUpdate GUID={} diff={}",
            go->GetGUID().ToString(), diff);

        float range = 8.0f;
        Map::PlayerList const& players = go->GetMap()->GetPlayers();

        for (Map::PlayerList::const_iterator itr = players.begin(); itr != players.end(); ++itr)
        {
            Player* player = itr->GetSource();
            if (!player || !player->IsInWorld() || player->isDead())
                continue;

            if (go->GetDistance(player) <= range)
            {
                player->SetRestState(0);

                uint32 nextLevelXP    = player->GetUInt32Value(PLAYER_NEXT_LEVEL_XP);
                float currentRestBonus = player->GetRestBonus();
                float speedMultiplier  = 0.01f;
                float addedBonus       = nextLevelXP * speedMultiplier * (diff / 1000.0f);
                float maxRestBonus     = nextLevelXP * 1.5f;

                if (currentRestBonus + addedBonus < maxRestBonus)
                    player->SetRestBonus(currentRestBonus + addedBonus);
                else
                    player->SetRestBonus(maxRestBonus);
            }
        }
    }
};

void AddMyPlayerScripts()
{
    new item_rest_tent();
    new go_rest_tent();
}
