"""Host C compiler required. Fake hardware/LVGL does not render the UI."""
import os,pathlib,subprocess,tempfile
root=pathlib.Path(__file__).resolve().parents[1]
source=(root/"main/ui/screens/ui_Screen1.c").read_text()
# Compile exact callback/state code, not a reimplementation of the menu logic.
state=source[source.index("static unsigned mode"):source.index("static void show(unsigned page);")]
action=source[source.index("static void action("):source.index("static lv_obj_t *button(")]
brightness=source[source.index("static void apply_brightness("):source.index("static void show(unsigned page)\n")]
with tempfile.TemporaryDirectory() as work:
 work=pathlib.Path(work)
 (work/"actions_under_test.h").write_text(state+"\nstatic void show(unsigned page);\n"+action+brightness)
 for name in ["test_startup","test_actions","test_cst820"]:
  exe=work/name
  subprocess.run([os.environ.get("CC","cc"),"-std=c11","-Wall","-Wextra","-Werror","-Wno-unused-variable","-Wno-misleading-indentation","-I",str(root/"tests/stubs"),"-I",str(work),str(root/"tests"/(name+".c")),"-o",str(exe)],check=True)
  subprocess.run([str(exe)],check=True)

 for name,defines in [("test_actions",["-DDASH_CONTROL_CAN_BENCH=1"]),("test_control_can",[])]:
  exe=work/(name+"_bench")
  subprocess.run([os.environ.get("CC","cc"),"-std=c11","-Wall","-Wextra","-Werror","-Wno-unused-variable","-Wno-misleading-indentation","-I",str(root/"tests/stubs"),"-I",str(root/"main"),"-I",str(work)]+defines+[str(root/"tests"/(name+".c")),"-o",str(exe)],check=True)
  subprocess.run([str(exe)],check=True)
