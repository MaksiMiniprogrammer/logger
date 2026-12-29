from conan import ConanFile
from conan.tools.gnu import GnuToolchain
from conan.tools.files import copy
import os


class LoggerConan(ConanFile):
    name = "logger"
    version = "1.0"
    settings = "os", "compiler", "build_type", "arch"

    def export_sources(self):
        src_project_dir = os.path.abspath(os.path.join(self.recipe_folder, "..", "logger"))
        copy(self, "Makefile", src=src_project_dir, dst=self.export_sources_folder)
        copy(self, "include/*", src=src_project_dir, dst=self.export_sources_folder)
        copy(self, "src/*", src=src_project_dir, dst=self.export_sources_folder)

    def layout(self):
        self.folders.source = "."
        self.folders.build = "build"

    def generate(self):
        tc = GnuToolchain(self)
        tc.generate()

    def build(self):
        self.run(
            f"make -f {os.path.join(self.source_folder, 'Makefile')} build "
            f"ROOT_DIR={self.source_folder} "
            f"BUILD_DIR={self.build_folder}"
        )

    def package(self):
        copy(self, "*.so*", src=os.path.join(self.build_folder, "lib"), dst=os.path.join(self.package_folder, "lib"))
        copy(self, "*.a", src=os.path.join(self.build_folder, "lib"), dst=os.path.join(self.package_folder, "lib"))
        copy(self, "*.h", src=os.path.join(self.build_folder, "include"), dst=os.path.join(self.package_folder, "include"))
        copy(self, "*.hpp", src=os.path.join(self.build_folder, "include"), dst=os.path.join(self.package_folder, "include"))

    def package_info(self):
        self.cpp_info.libs = ["logger"]
