/* مولّد بأداة native/jsc من public/football: لا تعدّله هنا */
#pragma once
#include "core/types.h"
#include "core/fields.h"
#include "settings/settings.h"
#include "ball/ball.h"
#include "player/player.h"
#include "match/match.h"
#include "team/team.h"
#include "passing/passing.h"
#include "shooting/shooting.h"
#include "goalkeeper/goalkeeper.h"
#include "animation/animation.h"
#include "club/club.h"
#include "settings/settings.inl.h"
#include "ball/ball.inl.h"
#include "player/player.inl.h"
#include "match/match.inl.h"
#include "team/team.inl.h"
#include "goalkeeper/goalkeeper.inl.h"
#include "animation/animation.inl.h"
#include "club/club.inl.h"
namespace g {
void init_data();
void init_config();
void init_BallPhysics();
void init_roster();
void init_tune();
void init_MatchManager();
void init_PossessionManager();
void init_AnimationController();
void init_RootMotion();
void init_PlayerCollision();
void init_ContactReactions();
void init_InteractionSystem();
void init_BallController();
void init_PlayerController();
void init_MatchRules();
void init_Training();
void init_InjurySystem();
void init_TeamAI();
void init_TeamCoordinationAI();
void init_TacticalAI();
void init_DecisionSystem();
void init_PlayerAI();
void init_BallSeekingAI();
void init_OffBallMovementAI();
void init_PassingAI();
void init_ThroughBallAI();
void init_DribblingAI();
void init_ShootingAI();
void init_DefensiveAI();
void init_PressingAI();
void init_TacklingAI();
void init_GoalkeeperAI();
void init_PlayerSwitchingAI();
void init__link();
void init_MotionController();
void init__human();
void init_BodyLayers();
void init_MotionMatching();
void init_AnimationBlending();
void init_faces();
void init__state();
void init_sim();
void init__club_state();
void init_cards();
void init_league();
void init_club();
void init__club_link();
inline void initAll() {
  init_data();
  init_config();
  init_BallPhysics();
  init_roster();
  init_tune();
  init_MatchManager();
  init_PossessionManager();
  init_AnimationController();
  init_RootMotion();
  init_PlayerCollision();
  init_ContactReactions();
  init_InteractionSystem();
  init_BallController();
  init_PlayerController();
  init_MatchRules();
  init_Training();
  init_InjurySystem();
  init_TeamAI();
  init_TeamCoordinationAI();
  init_TacticalAI();
  init_DecisionSystem();
  init_PlayerAI();
  init_BallSeekingAI();
  init_OffBallMovementAI();
  init_PassingAI();
  init_ThroughBallAI();
  init_DribblingAI();
  init_ShootingAI();
  init_DefensiveAI();
  init_PressingAI();
  init_TacklingAI();
  init_GoalkeeperAI();
  init_PlayerSwitchingAI();
  init__link();
  init_MotionController();
  init__human();
  init_BodyLayers();
  init_MotionMatching();
  init_AnimationBlending();
  init_faces();
  init__state();
  init_sim();
  init__club_state();
  init_cards();
  init_league();
  init_club();
  init__club_link();
}
}  // namespace g
