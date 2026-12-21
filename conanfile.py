from conan import ConanFile
from conan.tools.cmake import cmake_layout


class AccelByteSdkCppConan(ConanFile):
    name = "accelbyte-sdk-cpp"
    version = "0.1.0"
    license = "MIT"
    settings = "os", "compiler", "build_type", "arch"
    generators = "CMakeToolchain", "CMakeDeps"

    def requirements(self):
        self.requires("libcurl/8.20.0")
        self.requires("nlohmann_json/3.11.3")
        self.requires("ixwebsocket/12.0.0")
        self.requires("mbedtls/3.6.5")

    def layout(self):
        cmake_layout(self)
