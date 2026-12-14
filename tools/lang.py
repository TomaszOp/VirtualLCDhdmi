# Wersja jezykowa komunikatow konsoli i napisow na ekranie - parametr custom_language w platformio.ini.
# Language of console messages and on-screen texts - option custom_language in platformio.ini.
#
# custom_language = PL  ->  -D VLCD_LANG_SET -D VLCD_LANG_PL  ->  src/lang/Lang.h dolacza lang_pl.h
# Nowy jezyk XX: plik src/lang/lang_xx.h + linia #elif w src/lang/Lang.h (opis w Lang.h).
import os

Import("env")  # noqa: F821

lang = env.GetProjectOption("custom_language", "PL").strip().upper()  # noqa: F821
src_dir = env.subst("$PROJECT_SRC_DIR")  # noqa: F821
lang_dir = os.path.join(src_dir, "lang")
available = sorted(
    f[len("lang_"):-len(".h")].upper()
    for f in os.listdir(lang_dir)
    if f.startswith("lang_") and f.endswith(".h")
)

if lang not in available:
    print("lang: nieznany jezyk / unknown language custom_language = %s (dostepne / available: %s)"
          % (lang, ", ".join(available)))
    env.Exit(1)  # noqa: F821

print("lang: %s" % lang)
env.Append(CPPDEFINES=["VLCD_LANG_SET", "VLCD_LANG_" + lang])  # noqa: F821
