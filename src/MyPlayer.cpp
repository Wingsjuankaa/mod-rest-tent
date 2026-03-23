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

    bool OnUse(Player* player, Item* /*item*/, SpellCastTargets const& /*targets*/) override
    {
        if (!sObjectMgr->GetGameObjectTemplate(GO_TENT_ID))
        {
            LOG_ERROR("module", "[RestTent] gameobject_template {} no existe en la BD.", GO_TENT_ID);
            ChatHandler(player->GetSession()).PSendSysMessage(
                "|cffFF0000[RestTent]|r Error al desplegar la tienda. Contacta a un GM.");
            return true;
        }

        float x, y, z;
        player->GetClosePoint(x, y, z, 2.0f);

        GameObject* go = player->SummonGameObject(
            GO_TENT_ID, x, y, z, player->GetOrientation(),
            0, 0, 0, 0, TENT_DURATION);

        if (!go)
        {
            LOG_ERROR("module", "[RestTent] SummonGameObject retorno nullptr. Jugador='{}' map={} ({:.2f},{:.2f},{:.2f})",
                player->GetName(), player->GetMapId(), x, y, z);
            ChatHandler(player->GetSession()).PSendSysMessage(
                "|cffFF0000[RestTent]|r No se pudo desplegar la tienda. Contacta a un GM.");
            return true;
        }

        ChatHandler(player->GetSession()).PSendSysMessage(
            "|cffFFD700Has desplegado la tienda de campaña.|r ¡Hora de descansar!");

        player->DestroyItemCount(ITEM_TENT_ID, 1, true);
        return true;
    }
};

class go_rest_tent : public GameObjectScript
{
public:
    go_rest_tent() : GameObjectScript("go_rest_tent") { }

    void OnUpdate(GameObject* go, uint32 diff) override
    {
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

                uint32 nextLevelXP     = player->GetUInt32Value(PLAYER_NEXT_LEVEL_XP);
                float  currentRestBonus = player->GetRestBonus();
                float  addedBonus       = nextLevelXP * 0.01f * (diff / 1000.0f);
                float  maxRestBonus     = nextLevelXP * 1.5f;

                player->SetRestBonus(std::min(currentRestBonus + addedBonus, maxRestBonus));
            }
        }
    }
};

void AddMyPlayerScripts()
{
    new item_rest_tent();
    new go_rest_tent();
}
