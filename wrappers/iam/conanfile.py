from conan import ConanFile


class AccelByteSdkIamWrapperConan(ConanFile):
    python_requires = "accelbyte-sdk-base/0.1.0"
    python_requires_extend = "accelbyte-sdk-base.AccelByteRecipe"
    kind = "wrapper"
    module = "iam"
    wraps = ("Iam", "LoginQueue")
