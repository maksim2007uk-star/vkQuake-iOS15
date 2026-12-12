#include "quakedef.h"
#include <math.h>

static float vkq_wrap_angle_delta (float target, float current)
{
	float d = fmodf (target - current, 360.0f);
	if (d > 180.0f)
		d -= 360.0f;
	if (d < -180.0f)
		d += 360.0f;
	return d;
}

float VKQ_iOS_AimAssistTick (int enabled, float strength, int look_active, int fire_active, int move_active, float dt)
{
	if (!enabled)
		return 1.0f;
	if (cls.state != ca_connected || cls.signon != SIGNONS || key_dest != key_game)
		return 1.0f;
	if (cl.paused || cl.intermission || cl.stats[STAT_HEALTH] <= 0)
		return 1.0f;
	if (!sv.active || !sv.qcvm.edicts || cl.viewentity <= 0 || cl.viewentity >= sv.qcvm.num_edicts)
		return 1.0f;

	if (strength < 0.05f)
		strength = 0.05f;
	if (strength > 1.0f)
		strength = 1.0f;

	qcvm_t *prev_qcvm = qcvm;
	PR_SwitchQCVM (&sv.qcvm);

	edict_t *player_ed = EDICT_NUM (cl.viewentity);
	if (!player_ed || player_ed->free)
	{
		PR_SwitchQCVM (prev_qcvm);
		return 1.0f;
	}

	vec3_t eye_pos;
	VectorAdd (player_ed->v.origin, player_ed->v.view_ofs, eye_pos);

	float cur_yaw = cl.viewangles[YAW];
	float cur_pitch = cl.viewangles[PITCH];

	float	 max_fov = 8.0f + 6.0f * strength; // ~8.6 .. 14.0 deg
	float	 max_dist = 1600.0f;
	float	 best_score = 1e9f;
	float	 best_dyaw = 0.0f;
	float	 best_dpitch = 0.0f;
	float	 best_ang = 999.0f;
	qboolean found = false;

	for (int i = 1; i < sv.qcvm.num_edicts; i++)
	{
		edict_t *ed = EDICT_NUM (i);
		if (!ed || ed->free || ed == player_ed)
			continue;
		if (!((int)ed->v.flags & FL_MONSTER))
			continue;
		if (ed->v.health <= 0.0f || ed->v.deadflag != DEAD_NO)
			continue;
		if (ed->v.solid == SOLID_NOT || ed->v.takedamage == DAMAGE_NO)
			continue;

		vec3_t target_pos, delta;
		target_pos[0] = ed->v.origin[0] + 0.5f * (ed->v.mins[0] + ed->v.maxs[0]);
		target_pos[1] = ed->v.origin[1] + 0.5f * (ed->v.mins[1] + ed->v.maxs[1]);
		target_pos[2] = ed->v.origin[2] + ed->v.mins[2] + 0.65f * (ed->v.maxs[2] - ed->v.mins[2]);

		VectorSubtract (target_pos, eye_pos, delta);
		float horiz = sqrtf (delta[0] * delta[0] + delta[1] * delta[1]);
		float dist = sqrtf (horiz * horiz + delta[2] * delta[2]);
		if (dist < 1.0f || dist > max_dist)
			continue;

		float target_yaw = atan2f (delta[1], delta[0]) * (180.0f / 3.14159265f);
		float target_pitch = -atan2f (delta[2], horiz) * (180.0f / 3.14159265f);

		float dyaw = vkq_wrap_angle_delta (target_yaw, cur_yaw);
		float dpitch = target_pitch - cur_pitch;
		float ang_dist = sqrtf (dyaw * dyaw + dpitch * dpitch);

		if (ang_dist > max_fov)
			continue;

		// Line of sight check: never pull through walls or closed doors
		trace_t tr = SV_Move (eye_pos, vec3_origin, vec3_origin, target_pos, MOVE_NORMAL, player_ed);
		if (tr.fraction < 1.0f && tr.ent != ed)
			continue;

		float score = ang_dist + (dist / 1600.0f) * 1.5f;
		if (score < best_score)
		{
			best_score = score;
			best_dyaw = dyaw;
			best_dpitch = dpitch;
			best_ang = ang_dist;
			found = true;
		}
	}

	PR_SwitchQCVM (prev_qcvm);

	if (!found)
		return 1.0f;

	float sticky_scale = 1.0f;
	if (best_ang < 6.0f)
	{
		float closeness = 1.0f - (best_ang / 6.0f);
		sticky_scale = 1.0f - (0.45f * strength * closeness);
	}

	if ((look_active || fire_active || move_active) && best_ang > 0.15f)
	{
		if (dt <= 0.001f || dt > 0.05f)
			dt = 0.016f;

		float pull_mult = fire_active ? 1.35f : (look_active ? 1.0f : 0.55f);
		float rate = (3.0f + 9.0f * strength) * pull_mult;
		float frac = 1.0f - expf (-rate * dt);
		if (frac > 0.35f)
			frac = 0.35f;

		cl.viewangles[YAW] += best_dyaw * frac;
		cl.viewangles[PITCH] += best_dpitch * frac;
		if (cl.viewangles[PITCH] > 80.0f)
			cl.viewangles[PITCH] = 80.0f;
		if (cl.viewangles[PITCH] < -70.0f)
			cl.viewangles[PITCH] = -70.0f;
	}

	return sticky_scale;
}
