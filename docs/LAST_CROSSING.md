# The Last Crossing · First playable map

[Roadmap and acceptance criteria](ROADMAP.md#the-last-crossing) · [Current build status](DEVELOPMENT_STATUS.md)

**Design proposal · 16 December 2026.** Two Paladins arrive separately, meet at a candlelit shrine and approach a goblin-held mill yard together. The turning wheel identifies the destination. The bridge frames the flooded parish beyond the fight. The first playable route ends in the courtyard.

![Two roads converge at a shrine below a watermill. A cobbled yard leads to a stone bridge across the river. Numbers refer to the route key below.](last-crossing.svg)

*The Last Mill Crossing* · [Open the numbered concept at full size](last-crossing.svg). This oblique illustration establishes composition and mood. Use the dimensions below for the first blockout. Perspective and painted shadows make the image unsuitable as a heightmap.

## Route key

| Key | Place | What to build and check |
| --- | --- | --- |
| 1 | Western parish road | Start one Paladin under the trees, outside enemy detection. Keep the shrine visible past the canopy. |
| 2 | Southern farmland | Start the second Paladin between stubble fields. Use the fence line to guide the player toward the same shrine. |
| 3 | Wayside shrine | Merge the roads around a candlelit island. Leave room for both players to pass. Use the shrine as a visible meeting point without requiring an interaction. |
| 4 | Ruined watermill | Place the wheel against the millrace. Keep the approach clear of the roof silhouette. The interior can stay closed. |
| 5 | Cobbled courtyard | Leave the centre open. Use low walls, a woodpile and the broken granary as distinct cover positions. Test entry from the shrine and retreat along the same road. |
| 6 | Old stone bridge | Frame the exit. Make the first boundary obvious with physical debris beyond the fight. Check the road around the south wall for an accidental bypass. |
| 7 | Cemetery trail | Show a narrow woodland spur. Close the far end naturally until a return loop is ready for testing. |
| 8 | Drowned village | Keep the flooded houses as distant scenery. Reserve village traversal and the ferry story for later work. |

## Blockout before art

Start with a roughly **100 × 100 m** section inside a proposed 505 × 505 vertex Landscape. At one metre per interval the full terrain spans 504 × 504 m. Keep the outer area inexpensive until the route works. These figures are tuning targets.

| Feature | First trial | How to judge it |
| --- | --- | --- |
| Camera | 50–60° down from horizontal, 45° yaw, 25–40 m visible ground width | Check both approaches and the courtyard at both zoom limits with the HUD visible. |
| Roads | 5–7 m main road, 3–4 m trail | Two Paladins can pass each other without snagging on fences or the shrine. |
| Yard | About 25 m across | Players can see attack cues, move around cover and reach the far side without losing their characters behind the roof. |
| Bridge | 5–7 m clear deck | Check parapet collision and the transition from paving to the deck wherever accessible. |

Build the ground, walls and cover with simple shapes first. Walk both paths at actual movement speed. Record the time from each spawn to the shrine and to first contact. If one player can trigger the fight before seeing the other approach, adjust the bend or detection range and repeat with the starting roles reversed.

## Environment production

1. **Draw the plan from above.** Give terrain, waterways, roads, settlement pads, spawn points, encounter bounds and exclusion masks a common origin, scale and orientation. Mark the bridge ends and wheel as alignment checks.
2. **Shape the land.** Start in Unreal Landscape. For external generation, import a 16-bit grayscale heightmap and record the horizontal scale, elevation range and water level. Keep base relief, river cuts and road grading on separate edit layers. Verify the river flows downhill and the yard drains toward the bank. Use separate meshes for the bridge and overhangs.
3. **Build the kit.** Use Blender for dimensioned walls, openings and walkable surfaces. Use TRELLIS.2 for individual props such as carved markers, stumps and damaged masonry. Check rights, checksum, scale, pivots, normals, UVs, materials, collision and detail levels before reuse. Follow the [asset workflow](ROADMAP.md) for registration and packaged checks.
4. **Paint the ground.** Blend soil, wet mud, dead and living grass, limestone, gravel, tilled earth and cobblestone by slope, moisture and authored masks. Carry a pale road through dark woodland to the warm shrine. Keep the river cool and reserve the crescent and wheat banner for the goblins.
5. **Populate in the editor.** Use seeded Unreal PCG placement for reeds, undergrowth, stones and field edges. Exclude spawn pads, paths, entrances, the yard and sightlines. Keep hand-placed cover independent of regeneration. Cook gameplay collision consistently for server and clients. Cosmetic scatter must never change traversal or visibility checks.
6. **Finish through the play camera.** Fade obstructing roofs and foreground trees locally. Check silhouettes and ground targeting before adding mist, lanterns and water effects. Compare the same camera views before and after dressing the scene.

For later regions, consider a versioned world preset with a seed, terrain settings, masks and protected manual edits. Test regeneration by changing vegetation density and confirming that roads, cover and spawn coordinates stay fixed. Any shared generator should follow the [Rust tooling policy](../AGENTS.md). Keep optional offline experiments outside the build. No generator or new CLI commands are assumed here.

## Evidence to collect

The roadmap owns completion. Keep each result with the build revision, map revision and test conditions.

| Stage | Evidence |
| --- | --- |
| A01 · before enemies | Walk both routes on a packaged dedicated server. Capture a navigation overlay and both client views. Probe the riverbank, wheel, walls and bridge edges for gaps, bypasses and fall-throughs. Verify server cooking and repeat after collision changes. |
| AI01 · one proxy | Draw the Scavenger around the woodpile, lose its attention and disconnect its target. Record path failures, recovery and return home. |
| P01–P03 · encounter | Test the Swordsman in the open and the Bowyer across solid cover. Confirm that both clients agree on blocked attacks, all three deaths, one completion and reset. Repeat with a disconnect and a late join. |
| UX01 and performance | Observe an uncoached pair finding the shrine and yard. Compare frame times along the same route before and after dressing. A provisional client target is 60 FPS at 1440p (16.7 ms per frame). Record hardware and settings. Track dedicated-server timing, memory and navigation separately. |

## Artwork record

AI-generated project concept *The Last Mill Crossing.png*, 1672 × 941 px. Original PNG SHA-256 `acfc9adf54540637da47eddbc7564755f7b83eaa16c34bd0815e2f16fce9a3e1`. The documentation plate embeds a compressed copy with eight numbered markers. It is a design reference, outside Unreal content and packaging.
