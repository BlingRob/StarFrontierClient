from conan import ConanFile
from conan.tools.cmake import CMake

class StarFrontierClientRecipe(ConanFile):
    settings = "os", "compiler", "build_type", "arch"
    generators = "CMakeToolchain", "CMakeDeps"

    def requirements(self):
        self.requires("quill/10.0.1")
        self.requires("tomlplusplus/3.4.0")
        self.requires("sfml/2.6.2")
        self.requires("imgui-sfml/2.6.1")      

    def build(self):
        cmake = CMake(self)
        cmake.configure()
        cmake.build()