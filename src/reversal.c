#include "reversal.h"


void Exit(GOBJ *menu) 
{
    stc_match->state = 3;
    Match_EndVS();
}


void Event_Init(GOBJ *gobj)
{
}

static void UpdatePosition(GOBJ *fighter) {
    FighterData *data = fighter->userdata;

    Vec3 pos = data->phys.pos;
    data->coll_data.topN_Curr = pos;
    data->coll_data.topN_CurrCorrect = pos;
    data->coll_data.topN_Prev = pos;
    data->coll_data.topN_Proj = pos;
    data->coll_data.coll_test = *stc_colltest;

    JOBJ *jobj = fighter->hsd_object;
    jobj->trans = data->phys.pos;
    JOBJ_SetMtxDirtySub(jobj);

    // Update static hmn block coords
    Fighter_SetPosition(data->ply, data->flags.ms, &data->phys.pos);
}
static Vec3 cpu_pos = { -5, 0, 0 };
static Vec3 hmn_pos = { 5, 0, 0 };
static float cpu_facing_direction = -1;
static float hmn_facing_direction = 1;
static void Reset(void){
    
    event_vars->Savestate_Load_v1(event_vars->savestate, Savestate_Silent);

    GOBJ *hmn = Fighter_GetGObj(0);
    GOBJ *cpu = Fighter_GetGObj(1);
    FighterData *hmn_data = hmn->userdata;
    FighterData *cpu_data = cpu->userdata;

    hmn_data->facing_direction = hmn_facing_direction;
    cpu_data->facing_direction = cpu_facing_direction;
    
    hmn_data->phys.pos = hmn_pos;
    cpu_data->phys.pos = cpu_pos;

    UpdatePosition(hmn);
    UpdatePosition(cpu);

}

void Event_Think(GOBJ *event)
{
    GOBJ *cpu = Fighter_GetGObj(1);
    FighterData *cpu_data = cpu->userdata;
    // if (event_vars->game_timer == 1){
    //     event_vars->Savestate_Save_v1(event_vars->savestate, Savestate_Silent);
    //     Reset();
    //     
    // }
    cpu_data->flags.no_reaction_always = 1;
    cpu_data->flags.nudge_disable = 1;
    cpu_data->grab.vuln = 0x1FF;
    cpu_data->dmg.percent = 0;
    Fighter_SetHUDDamage(cpu_data->ply, 0);

    // if new state, apply colanim
    if (cpu_data->TM.state_frame <= 1)
    {
        Fighter_ColAnim_Apply(cpu_data, INTANG_COLANIM, 0);
    }
}

EventMenu *Event_Menu = &Menu_Main;
