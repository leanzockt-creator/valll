# Competitive Design Package (Increment 01)

## 1) Agent Roster (20 Original Agents)

Balance assumptions:

- Health: 100
- Heavy armor bonus: +50 effective health
- Round timer baseline: 110 seconds

### Duelists

#### 1. Razeon (Duelist)
- Passive: **Momentum Lattice** - gain +8% move speed for 2.5s after a kill.
- Ability 1: **Pulse Jab** - short cone shock, 25 damage, 2 charges, 22s recharge.
- Ability 2: **Slip Burst** - 8m directional dash, 1 charge, 32s cooldown.
- Signature: **Arc Thread** - tether to wall edge and swing across gap for 1.4s, 35s cooldown.
- Ultimate: **Overcrank** - +15% fire rate, instant reloads for 10s, 6 ult points.

#### 2. Vanta (Duelist)
- Passive: **Kill Echo** - enemy death markers persist 2s longer for Vanta only.
- Ability 1: **Rift Buckshot** - 5m burst, 35 max damage, 18s recharge.
- Ability 2: **Sear Dart** - projectile, 40 impact + 20 over 4s, 1 charge.
- Signature: **Mirror Feint** - create moving hologram for 6s, 38s cooldown.
- Ultimate: **Predator Veil** - near-silent movement + red enemy outlines at 12m for 8s.

#### 3. Flint (Duelist)
- Passive: **Hot Hands** - incendiary zones deal 10% less damage to Flint.
- Ability 1: **Cinder Kick** - flame wave 12m, 30 damage + burn 10, 2 charges.
- Ability 2: **Breach Jump** - explosive vertical jump, 24s cooldown.
- Signature: **Flash Coil** - delayed 1.1s pop flash, radius 7m, 34s cooldown.
- Ultimate: **Furnace Run** - sprint trail burns (18 DPS) for 9s.

#### 4. Hexa (Duelist)
- Passive: **Reflex Ledger** - first incoming crowd-control duration reduced by 30%.
- Ability 1: **Vector Knives** - 3 thrown blades, 45 body / 120 head each.
- Ability 2: **Jolt Step** - micro-teleport 5m, 2 charges, 28s cooldown each.
- Signature: **Pulse Scan Slash** - reveals enemies in 10m arc for 1.5s.
- Ultimate: **Zero Delay** - no equip times for 12s.

#### 5. Drift (Duelist)
- Passive: **Airstream** - +20% air control.
- Ability 1: **Skim Mine** - rolling mine, 60 damage on detonation, 1 charge.
- Ability 2: **Phase Vault** - leap with 30% incoming damage reduction for 1.2s.
- Signature: **Tailwind Wall** - thin moving wind wall, blocks vision 6s.
- Ultimate: **Cyclone Core** - radial knockback pulse every 2s for 8s.

### Controllers

#### 6. Morrow (Controller)
- Passive: **Smoke Discipline** - smokes last +1.5s.
- Ability 1: **Char Fog** - 5.5m smoke, duration 13s, 2 charges.
- Ability 2: **Tar Line** - ground slow strip, 30% slow for 7s.
- Signature: **Ash Curtain** - place two linked one-way smoke anchors, 40s cooldown.
- Ultimate: **Blackout Ring** - 18m EMP dome disables minimap for enemies, 10s.

#### 7. Solace (Controller)
- Passive: **Signal Dampener** - revealed duration reduced by 25%.
- Ability 1: **Prism Cloud** - refractive smoke with shimmer edges, 12s.
- Ability 2: **Sound Blind** - 8m pulse muffles footsteps and shots 5s.
- Signature: **Route Mask** - tunnel of fog in straight line 20m, 35s cooldown.
- Ultimate: **Null Field** - suppress abilities in 12m zone for 7s.

#### 8. Tide (Controller)
- Passive: **Hydro Shell** - first bullet spread penalty reduced 10%.
- Ability 1: **Mist Orb** - water smoke sphere, 14s.
- Ability 2: **Riptide Slip** - slippery zone, enemies lose precision for 6s.
- Signature: **Breaker Wall** - segmented wave wall crossing map, 18s lifetime.
- Ultimate: **Floodgate** - map-wide low fog + audio distortion for 11s.

#### 9. Obel (Controller)
- Passive: **Stonebound** - receive 8% less explosion damage.
- Ability 1: **Granite Pillar** - summon partial cover for 9s.
- Ability 2: **Dust Bloom** - opaque dust cloud, radius 4.5m, 10s.
- Signature: **Fault Lock** - line fissure slows and reveals on step, 30s cooldown.
- Ultimate: **Citadel Rise** - temporary multilevel stone structure for 16s.

#### 10. Quell (Controller)
- Passive: **Cool Mind** - no aim punch from first hit each duel.
- Ability 1: **Haze Cell** - deployable smoke canister, remotely detonated.
- Ability 2: **Delay Grid** - ability cast time +20% in 8m area.
- Signature: **Crossfade** - two-zone dynamic vision blocker, 38s cooldown.
- Ultimate: **Dead Air** - suppresses all weapon inspect/reload sounds enemy-side for 9s.

### Sentinels

#### 11. Bastion (Sentinel)
- Passive: **Anchor Plate** - +15 armor on pistol rounds.
- Ability 1: **Trip Latch** - tripline root for 1.8s, 2 charges.
- Ability 2: **Guard Drone** - stationary turret (10 DPS), 1 charge.
- Signature: **Lock Mesh** - doorway barrier, 500 HP, 40s cooldown.
- Ultimate: **Fortress Protocol** - converts planted site into fortified zone (+20 armor allies) for 12s.

#### 12. Nyx (Sentinel)
- Passive: **Shadow Keeper** - enemy gadgets outlined through smoke at 15m.
- Ability 1: **Snare Disk** - thrown trap, 35 damage and 40% slow.
- Ability 2: **Quiet Beacon** - anti-footstep pulse radius 9m for 8s.
- Signature: **Backline Ward** - rear-flank alert to team, 30s cooldown.
- Ultimate: **Night Corridor** - creates low-light corridor only Nyx team sees clearly.

#### 13. Circuit (Sentinel)
- Passive: **Battery Reserve** - gadget recharge starts 20% earlier.
- Ability 1: **Arc Trap** - stun trap 1.2s, 2 charges.
- Ability 2: **Pulse Fence** - electric fence segment, 25 DPS.
- Signature: **Node Tower** - ping radar every 3s in 16m.
- Ultimate: **Grid Surge** - all traps reactivate instantly and gain +50% trigger radius for 10s.

#### 14. Warder (Sentinel)
- Passive: **Last Stand** - remain combat-capable for 1s at lethal hit (once/round).
- Ability 1: **Bulwark Panel** - angled cover with 600 HP.
- Ability 2: **Impact Mine** - anti-rush concussion mine.
- Signature: **Claim Zone** - slows enemies by 35% in 7m circle.
- Ultimate: **Siege Lock** - closes one major lane with reinforced shutters for 9s.

#### 15. Luma (Sentinel)
- Passive: **Rescue Thread** - revive channel time on ally reduced by 20% in custom modes.
- Ability 1: **Glow Mine** - reveals hit enemies for 2.5s.
- Ability 2: **Safety Pulse** - 30 temporary shield to allies in 8m.
- Signature: **Beacon Net** - triangulated detection grid for 12s.
- Ultimate: **Second Horizon** - one ally self-revive window (6s) after elimination.

### Initiators

#### 16. Fray (Initiator)
- Passive: **Data Fragment** - damaged enemies remain pinged for +0.8s.
- Ability 1: **Breach Bolt** - wall-penetrating pulse, 20 damage + disorient.
- Ability 2: **Scout Hawk** - controllable recon drone, 12s battery.
- Signature: **Line Echo** - sonar line scan through two walls.
- Ultimate: **Frontbreaker** - three sequential concussive waves across site.

#### 17. Torque (Initiator)
- Passive: **Impact Analyst** - enemy armor value shown after first hit.
- Ability 1: **Clamp Grenade** - attachable nade, 65 damage at center.
- Ability 2: **Crowd Snap** - short pull toward center, 5m radius.
- Signature: **Route Probe** - bouncing sensor reveals moving enemies for 3s.
- Ultimate: **Seismic Mark** - mark all enemies; next hit on each deals +40 bonus damage.

#### 18. Oracle (Initiator)
- Passive: **Future Trace** - minimap shows ally LOS cones.
- Ability 1: **Sight Thread** - reveals first target in cone, 2 charges.
- Ability 2: **Mirage Pings** - fake footsteps at selected location for 6s.
- Signature: **Forecast Orb** - delayed scan after 2s arm time, 10m radius.
- Ultimate: **Open Ledger** - full enemy location snapshots every 2s for 8s.

#### 19. Kestrel (Initiator)
- Passive: **Recon Sprint** - +10% speed while ability utility is active.
- Ability 1: **Sky Marker** - aerial flare reveals in 9m zone.
- Ability 2: **Dive Flash** - downward projectile flash, 1.0s fuse.
- Signature: **Wing Relay** - sends drone that marks first two enemies.
- Ultimate: **Storm Eye** - rotating reveal beam across site, 12s.

#### 20. Helix (Initiator)
- Passive: **Adaptive Ping** - scanned enemies have louder footsteps for Helix team.
- Ability 1: **Prism Spike** - sticks to surfaces, emits 3 reveal pulses.
- Ability 2: **Vector Pull** - directional displacement pulse (2.5m push/pull).
- Signature: **Sync Burst** - debuffs enemy weapon swap speed by 25% for 5s.
- Ultimate: **Convergence** - creates central control point; enemies inside are periodically slowed/revealed.

## 2) Weapon Balance Sheet

| Class | Weapon | Cost | Body | Head | Armor Pen | RPM | Notes |
|---|---|---:|---:|---:|---:|---:|---|
| Sidearm | S-9 Wisp | 400 | 26 | 78 | 0.10 | 420 | accurate starter pistol |
| Burst Pistol | Triad-3 | 650 | 21x3 | 63x3 | 0.12 | 900 burst-cycle | burst sidearm |
| Heavy Pistol | Judgefire | 900 | 48 | 132 | 0.25 | 180 | high recoil |
| SMG | Flux-11 | 1200 | 22 | 66 | 0.08 | 780 | run-and-gun |
| SMG | Needle V | 1450 | 24 | 72 | 0.11 | 720 | tighter spread |
| Rifle | Standard AR "Sable" | 2900 | 36 | 144 | 0.20 | 600 | all-purpose |
| Rifle | Precision AR "Kite" | 3200 | 40 | 148 | 0.24 | 520 | low spray |
| Rifle | Burst AR "Radian" | 2800 | 34x3 | 119x3 | 0.18 | 720 burst-cycle | lane denial burst |
| Sniper | Light Sniper "Whisper" | 2100 | 82 | 255 | 0.30 | 48 | mobile sniper |
| Sniper | Heavy Sniper "Monarch" | 4800 | 140 | 320 | 0.45 | 36 | wall pressure |
| Shotgun | Pump "Talon-8" | 1700 | up to 110 | up to 180 | 0.05 | 70 | hard entry |
| Shotgun | Auto "Quarry" | 2400 | up to 82 | up to 135 | 0.08 | 210 | short-site hold |
| LMG | "Garrison" | 3400 | 31 | 93 | 0.26 | 520 | suppression fire |

Core mechanics:

- Patterned recoil per weapon family (fixed seeds per burst window)
- Dynamic spread bloom tied to stance/speed
- Distance falloff begins at 18m (SMG) / 28m (rifles) / 12m (shotguns)
- Penetration tiers: soft wall / hard wall / reinforced

## 3) Map Package (10 Competitive Maps)

Common structure:

- 3-lane macro routing
- two bomb sites
- attacker spawn split options
- defender fast-rotate lane + risky flank lane

### 1. Skyfoundry
- Theme: suspended industrial refinery above cloudline.
- Tactical note: defender tower control gives long A-lane vision but is vulnerable to split push via maintenance zipline.
- Verticality: high.

### 2. Ember District
- Theme: neon market district at night during emergency blackout.
- Tactical note: mid-control determines both site wraps; heavy smoke value.
- Verticality: medium.

### 3. Pale Quarry
- Theme: stepped stone excavation site with conveyors.
- Tactical note: attackers can fake B with conveyor noise paths.
- Verticality: high.

### 4. Drift Harbor
- Theme: storm-battered cargo port.
- Tactical note: rotating through flood tunnel is fast but loud.
- Verticality: low-medium.

### 5. Meridian Vault
- Theme: pristine data-bank fortress.
- Tactical note: narrow choke points reward initiator utility clearing.
- Verticality: low.

### 6. Iron Canopy
- Theme: jungle reclamation over abandoned military base.
- Tactical note: foliage sight blockers enable shallow lurk timings.
- Verticality: medium.

### 7. Halcyon Metro
- Theme: underground transit and maglev terminal.
- Tactical note: mid station grants shortest rotate to both sites.
- Verticality: medium.

### 8. Stormglass
- Theme: fractured glacier research complex.
- Tactical note: long-range sniper lanes balanced by breakable ice routes.
- Verticality: high.

### 9. Sunken Relay
- Theme: partially submerged comms station.
- Tactical note: water acoustics alter footstep readability.
- Verticality: medium.

### 10. Redline Citadel
- Theme: desert border fortress with thermal vents.
- Tactical note: vent jumps create unexpected post-plant angles.
- Verticality: high.

Callout system standards:

- Prefix by lane (`A-Main`, `Mid-Link`, `B-Back`)
- Named landmarks are short and unambiguous (`Tower`, `Vault`, `Vent`, `Fork`)
- Every minimap label max 12 characters
