"""Exercise native menus in an isolated Windows game with a vanilla test save.

Use a save with access to Rindir and Edgar. The mouse checks also assume the
Apparel row order of the default F11 Smoke fixture.
"""
import argparse
import os
from pathlib import Path
import re
import shutil
import subprocess
import sys

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
import harness


def counts(trace, item):
    pattern = rf"con: GetItemCount >> ([\d.]+)\n[^\n]*pad con: player.GetItemCount {item}\b"
    return [int(float(n)) for n in re.findall(pattern, trace, re.I)]


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("game", type=Path)
    parser.add_argument("binary", type=Path)
    parser.add_argument("stage", type=Path, help="new directory outside the game")
    parser.add_argument("--save", type=Path, help="test .ess (default: GAME/Saves/F11 Smoke.ess)")
    parser.add_argument("--trade-only", action="store_true", help="run rebinding, selling, buying and spell checks")
    args = parser.parse_args()
    game, binary, stage = args.game.resolve(), args.binary.resolve(), args.stage.resolve()
    save = args.save.resolve() if args.save else game / "Saves/F11 Smoke.ess"
    if not save.is_file():
        parser.error(f"Missing save {save}. Supply a test save with --save.")

    if stage.is_relative_to(game):
        raise ValueError("Use a new staging directory outside the game installation")
    stage.mkdir(parents=True, exist_ok=False)
    harness.junction(str(stage / "Data"), str(game / "Data"))
    (stage / "Saves").mkdir()
    shutil.copy2(save, stage / "Saves/Fixture.ess")
    if save.with_suffix(".obse").is_file():
        shutil.copy2(save.with_suffix(".obse"), stage / "Saves/Fixture.obse")
    for name in ("BlendSettings.ini", "DLCList.txt", "Oblivion_default.ini", "Plugins.txt"):
        if (game / name).is_file():
            shutil.copy2(game / name, stage / name)
    for name in ("viblivion", "VkShaders", "glyphs"):
        for root in (game, binary.parent):
            if (root / name).is_dir():
                shutil.copytree(root / name, stage / name, dirs_exist_ok=True)
    # Raw Windows builds only stage SDL/OpenAL. A retail game directory
    # has no packaged engine DLLs, so use the local build dependencies.
    runtime = stage / "viblivion"
    shaderc = runtime / "shaderc_shared.dll"
    if not shaderc.is_file():
        sdk = os.environ.get("VULKAN_SDK")
        if not sdk or not (Path(sdk) / "Bin" / shaderc.name).is_file():
            raise FileNotFoundError("Supply a packaged build with shaderc_shared.dll or set VULKAN_SDK")
        runtime.mkdir(exist_ok=True)
        shutil.copy2(Path(sdk) / "Bin" / shaderc.name, shaderc)
    for dll in (Path(__file__).resolve().parents[1] / "ffmpeg/bin").glob("*.dll"):
        if not (runtime / dll.name).is_file():
            shutil.copy2(dll, runtime / dll.name)
    shutil.copy2(binary, stage / "Oblivion.exe")
    env = dict(os.environ, VIBLIVION_ALLOW_MULTI="1", VIBLIVION_USER_DIR=str(stage))
    startup = subprocess.STARTUPINFO()
    startup.dwFlags |= subprocess.STARTF_USESHOWWINDOW
    startup.wShowWindow = subprocess.SW_HIDE

    base_ini = game / "Oblivion.ini"
    if not base_ini.is_file():
        base_ini = game / "Oblivion_default.ini"

    def run(name, steps, config=None, merchant=None):
        script = f"{name}.txt"
        (stage / script).write_text("\n".join(["wait:1", "con:set gamehour to 12", *steps, "quit"]))
        commands = ""
        if merchant:
            (stage / "merchant.txt").write_text(
                "scn SelectTestHood\nbegin Function {}\n"
                'ClickMenuButton "cont_background/page_layout/cont_contents/cont_window/'
                'cont_pane/cont_list_contents/Green_Robe_Hood" 1008\nend\n;;\n'
                "scn Shop\nref vendor\nbegin gamemode\n"
                f'let vendor := GetFormFromMod "Oblivion.esm" "{merchant}"\n'
                "vendor.SetBarterGold 30000\nvendor.Activate player 1\nend\n")
            commands = "12:RunScriptFile merchant.txt"
        shutil.copy2(config or base_ini, stage / "Oblivion.base.ini")
        # The mouse coordinates below refer to the second Apparel row in this save.
        defaults = [] if config else [
            "Controls:MenuTransferOne=001DFF04", "Controls:MenuTransferAll=002AFF05",
            "Controls:MenuDropOne=001DFF08", "Controls:MenuDropAll=0038FF05"]
        if name == "bindings":
            # Right Alt opens the menu, so its left-side alias cannot also drop a stack.
            defaults.extend(["Controls:Menu Mode=00B8FF01", "Controls:MenuDropOne=009CFF08"])
        harness.write_ini(stage, "Fixture", 65, 0, "1216x896", defaults + [
            "Controls:bUse Joystick=0", "Controls:fVersion=1.8000",
            "General:sLocalSavePath=Saves\\", "General:bHarnessConsoleLog=1", "General:bHarnessGodMode=0",
            "General:sHarnessShots=", "General:sHarnessTour=", "General:bHarnessPadTest=0", "General:bSaveOnTravel=0",
            "Display:iUIScale=125" if name == "spells" else "Display:iUIScale=100",
            "Display:bNativeResolution=0", "General:sHarnessConsole=" + commands,
            "General:sHarnessPadScript=@" + script])
        subprocess.run([stage / "Oblivion.exe"], cwd=stage, env=env, startupinfo=startup, check=True, timeout=240)
        log = (stage / "Harness.log").rename(stage / f"{name}-Harness.log")
        trace = log.read_text(errors="replace")
        assert "pad script: quit" in trace, log
        print(name, "completed", flush=True)
        return trace

    hoods = "con:player.GetItemCount 7101c"
    gold = "con:player.GetItemCount F"
    if not args.trade_only:
        inventory = ["con:player.removeallitems", "con:player.additem 7101c 9", "key:3c", "wait:0.6"]
        trace = run("drops", [*inventory, "down", "shot:drop-pad", "LS+X", hoods, "key:2a+1d+1c", hoods,
                              "shot:drop-keys", "key:36+9d+1c", hoods, "RB+X", hoods])
        assert counts(trace, "7101c") == [8, 7, 6, 0], trace

        mouse = ["cursor:0.19:0.35", "cursor:0.21:0.35", "mouse:down"]
        trace = run("clicks", [*inventory, *mouse, "mouse:up+1d", hoods, *mouse, "mouse:up+36+9d", hoods,
                               *mouse, "mouse:up+2a+b8", hoods])
        assert counts(trace, "7101c") == [9, 8, 0], trace

        trace = run("chest", ["con:player.removeallitems", "con:player.additem 7101c 8",
                              "con:player.placeatme 000086C1 1 75 0", "wait:1", "activate:container",
                              "LT", "wait:0.7", "down", "shot:store", "LB+A", hoods, "RB+A", hoods, "RT", "wait:0.5",
                              "shot:take", "A", "B", "key:1d+1c", hoods, "key:36+1c", hoods])
        assert "pad A: [pad hints] menu 1016 " in trace, trace
        assert counts(trace, "7101c") == [7, 0, 1, 8], trace

    # Rebind only the transfer modifier, close Controls to save, then restart for the sale.
    run("bindings", ["start", "down*3", "A", "wait:0.8", 'con:ClickMenuButton "#8" 1015', "wait:0.6",
                     "X", "RB*4", "up*3", "right", "A", "wait:0.5", "LS", "shot:bound", "B", "B", "wait:0.4"])
    saved = stage / "Oblivion.ini"
    bindings = saved.read_text(encoding="latin1")
    assert "MenuTransferOne=001DFF08" in bindings
    assert "MenuDropOne=001DFF08" in bindings  # Numpad Enter was rejected
    assert "MenuDropAll=00FFFF05" in bindings
    trade = ["con:player.moveto 0001d15e", "wait:3", "con:player.removeallitems",
             "con:player.additem F 10000", "con:player.additem 7101c 7", "wait:9",
             'con:ClickMenuButton "#8" 1009', "wait:1.5", "shot:buy", "LT", "wait:0.8"]
    trace = run("sales", [*trade, "shot:sell", "LS+A", hoods, gold, "key:9d+1c", hoods, gold, "shot:sell-keys",
                          "down:RB", "A", "up:RB", hoods, gold, "RT", "wait:1",
                          "down:LS", "con:Call SelectTestHood", "up:LS", hoods, gold,
                          "down:RB", "con:Call SelectTestHood", "up:RB", hoods, gold], saved, "0001D15E")
    items, coins = counts(trace, "7101c"), counts(trace, "F")
    # The merchant can already own hoods. Buy one, then the entire remaining stack.
    assert len(items) == 5 and items[:4] == [6, 5, 0, 1] and items[4] >= 7, trace
    assert len(coins) == 5 and 10000 < coins[0] < coins[1] < coins[2] > coins[3] > coins[4], trace

    trace = run("spells", ["con:player.moveto 0001fbac", "wait:3", "con:player.additem F 10000",
                           "wait:10", 'con:ClickMenuButton "#16" 1009', "wait:1", "shot:spells", gold,
                           "LB+A", gold, "RB+A", gold, "key:1d+1c", gold, "key:36+1c", gold,
                           "shot:spell-keys", "A"], merchant="0001FBAC")
    amounts = counts(trace, "F")
    assert len(amounts) == 5 and all(a > b for a, b in zip(amounts, amounts[1:])), trace
    assert "pad A: [pad hints] menu 1001 " in trace, trace
    print("Passed rebinding, selling, buying and spell purchase checks." if args.trade_only else "Passed all menu shortcut checks.")


if __name__ == "__main__":
    main()
