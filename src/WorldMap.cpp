#include "p1change/P1Change.h"

struct MapFollower;
struct MapPlayer
{
    u8 _00[0x108];
    PlayerCharacter character;
    PlayerMode mode;
    MapFollower* next;
    u8 _114[0x398 - 0x114];
};

struct MapLeader : MapPlayer
{
    PlayerModelMgr manager;
};

struct MapFollower : MapPlayer
{
    PlayerModelMgr* manager;
};

static_assert(sizeof(MapPlayer) == 0x398);


namespace p1change
{

    // get FieldGame::sInstance
    tPatch32u(0x02231CB8, lis(R::r23, 0x101D));
    tPatch32u(0x02231CDC, lwz(R::r23, R::r23, 0x1604));

    // utilize p1 character instead of RDashMgr::instance->isNSLU
    tPatch32u(0x02231CE4, lwzu(R::r10, R::r23, 0x30));

    // loops for each follower
    tPatch32u(0x02231D94, lwzu(R::r12, R::r23, 0x48));

    // bypass follower table
    tPatch32u(0x02231DA0,
        lwz(R::r3, R::r29, 0),
        b(0x44)
    );

    // use the leader's character to determine its model
    tPatch32u(0x0220E678,
        lwz(R::r12, R::r31, 0x108),
        rlwimi(R::r7, R::r12, 2, 27, 29)
    );

    tPatch32u(0x0220E688, lwz(R::r4, R::r7, 0x5B0));

    // followers wont use p1's active entry
    tPatch32u(0x0221A2D0, mullw(R::r27, R::r27, R::r6, true));

    // star voice fix
    tPatch32u(0x025E1190,
        lis(R::r12, 0x101D),
        lwz(R::r12, R::r12, 0x1604)
    );

    tPatch32u(0x025E119C, lwz(R::r10, R::r12, 0x30));

    // course entry voice fix
    tPatch32u(0x02246974, orr(R::r11, R::r11, R::r5, true));

    // update p1's character WITHOUT world map reload
    void updateLeaderCharacter(MapLeader* leader)
    {
        FieldGame* game = FieldGame::instance();

        const FieldGameData& data = game->getGameData();
        const FieldPlayerData& p1 = data.getPlayerData(0);
        const PlayerCharacter previous = leader->character;

        if (leader->character == p1.character)
        {
            return;
        }

        MapFollower* follower = leader->next;

        for (s32 i = 1; i < cPlayerCharacter_NumCore && follower; ++i)
        {
            if (follower->character == p1.character)
            {
                break;
            }


            follower = follower->next;
        }

        if (!follower || follower->character != p1.character || !follower->manager)
        {
            return;
        }


        PlayerModelMgr& lead = leader->manager;
        PlayerModelMgr& other = *follower->manager;

        PlayerModel* oldModel = static_cast<PlayerModel*>(lead.getModelBase());
        PlayerModel* newModel = static_cast<PlayerModel*>(other.getModelBase());



        std::swap(leader->manager, *follower->manager);
        std::swap(leader->character, follower->character);

        newModel->setPlayerNo(0);
        oldModel->setPlayerNo(previous);
    }

    tPointerCode(0x10049BA8, p1change::updateLeaderCharacter);
    // luckily this so happens to be an empty function in the leader's vtable

}
