from pathlib import Path
import runpy

spoken = runpy.run_path(str(Path(__file__).resolve().parents[1] / "connect/web_voice.py"))["spoken"]
assert spoken("NO_SOURCE", False) is None
assert spoken("Sadece metin", False) is None
assert spoken("Answer https://user:pass@example.org", True) is None
assert spoken("https://example.org", True) is None
assert spoken("Antalya. Kaynak: https://example.org/path?q=1", False).endswith("Kaynak: example.org")
assert spoken("Weather https://example.org", True).endswith("Source: example.org")
print("Spoken sources TR / EN PASS")
