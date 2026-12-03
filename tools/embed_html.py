# Gera src/index_html.h a partir de data/index.html antes de cada build.
# Assim existe UMA fonte da verdade para a página: edite só data/index.html.
#
# Roda automaticamente pelo PlatformIO (extra_scripts = pre:tools/embed_html.py)
# ou manualmente: python3 tools/embed_html.py
import os

try:
    Import("env")  # noqa: F821 - definido pelo PlatformIO/SCons
    project_dir = env["PROJECT_DIR"]  # noqa: F821
except NameError:
    project_dir = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))

src = os.path.join(project_dir, "data", "index.html")
dst = os.path.join(project_dir, "src", "index_html.h")
DELIM = "rawliteral"

with open(src, encoding="utf-8") as f:
    html = f.read()

if ')' + DELIM + '"' in html:
    raise SystemExit("index.html contem o delimitador )%s\" - troque DELIM em %s" % (DELIM, __file__))

header = (
    "#pragma once\n"
    "#include <Arduino.h>\n"
    "\n"
    "// ARQUIVO GERADO AUTOMATICAMENTE a partir de data/index.html por\n"
    "// tools/embed_html.py - NAO EDITE AQUI, edite data/index.html.\n"
    "// Cópia de reserva da página na Flash (PROGMEM), usada quando o SPIFFS\n"
    "// não tem o index.html (ex.: 'uploadfs' não foi executado).\n"
    'const char INDEX_HTML[] PROGMEM = R"' + DELIM + "(" + html + ")" + DELIM + '";\n'
)

old = None
if os.path.exists(dst):
    with open(dst, encoding="utf-8") as f:
        old = f.read()

if old != header:  # só reescreve se mudou (evita recompilar à toa)
    with open(dst, "w", encoding="utf-8") as f:
        f.write(header)
    print("embed_html: src/index_html.h atualizado a partir de data/index.html")
