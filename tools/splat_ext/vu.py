"""The segment type of the vector unit programs (`- [0x16b260, vu, vutext]` in the splat config): splat takes nothing
from the disc for it. configure.py assembles src/render/vu/<name>.vu with scripts/vuasm.py into the object that the
linker script names here."""
from pathlib import Path
from typing import Optional

from splat.segtypes.common.segment import CommonSegment
from splat.util import options


class PS2SegVu(CommonSegment):
    @staticmethod
    def is_text() -> bool:
        return True

    def get_linker_section(self) -> str:
        return ".text"

    def get_section_flags(self) -> Optional[str]:
        return "ax"

    def out_path(self) -> Optional[Path]:
        # Never written: it only gives the object its name, obj/asm/data/<name>.s.o.
        return options.opts.data_path / self.dir / f"{self.name}.s"

    def source_path(self) -> Path:
        return Path("src/render/vu") / f"{self.name}.vu"
