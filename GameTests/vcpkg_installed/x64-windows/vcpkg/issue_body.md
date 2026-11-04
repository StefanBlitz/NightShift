Package: libvorbis:x64-windows@1.3.7#4

**Host Environment**

- Host: x64-windows
- Compiler: MSVC 19.51.36260.0
- CMake Version: 3.30.1
-    vcpkg-tool version: 2025-10-16-71538f2694db93da4668782d094768ba74c45991
    vcpkg-scripts version: e9b9012b4e 2025-10-21 (1 year ago)

**To Reproduce**

`vcpkg install `

**Failure logs**

```
Downloading https://github.com/xiph/vorbis/archive/v1.3.7.tar.gz -> xiph-vorbis-v1.3.7.tar.gz
warning: Download https://github.com/xiph/vorbis/archive/v1.3.7.tar.gz failed -- retrying after 1000ms
warning: Download https://github.com/xiph/vorbis/archive/v1.3.7.tar.gz failed -- retrying after 2000ms
warning: Download https://github.com/xiph/vorbis/archive/v1.3.7.tar.gz failed -- retrying after 4000ms
error: https://github.com/xiph/vorbis/archive/v1.3.7.tar.gz: WinHttpSendRequest failed with exit code 12007. The server name or address could not be resolved
note: If you are using a proxy, please ensure your proxy settings are correct.
Possible causes are:
1. You are actually using an HTTP proxy, but setting HTTPS_PROXY variable to `https//address:port`.
This is not correct, because `https://` prefix claims the proxy is an HTTPS proxy, while your proxy (v2ray, shadowsocksr, etc...) is an HTTP proxy.
Try setting `http://address:port` to both HTTP_PROXY and HTTPS_PROXY instead.
2. If you are using Windows, vcpkg will automatically use your Windows IE Proxy Settings set by your proxy software. See: https://github.com/microsoft/vcpkg-tool/pull/77
The value set by your proxy might be wrong, or have same `https://` prefix issue.
3. Your proxy's remote server is out of service.
If you believe this is not a temporary download server failure and vcpkg needs to be changed to download this file from a different location, please submit an issue to https://github.com/Microsoft/vcpkg/issues
CMake Error at scripts/cmake/vcpkg_download_distfile.cmake:136 (message):
  Download failed, halting portfile.
Call Stack (most recent call first):
  scripts/cmake/vcpkg_from_github.cmake:120 (vcpkg_download_distfile)
  C:/Users/Vlad/AppData/Local/vcpkg/registries/git-trees/149b8037ad8023f0f1b130616cf1a90238083cb0/portfile.cmake:1 (vcpkg_from_github)
  scripts/ports.cmake:206 (include)



```

**Additional context**

<details><summary>vcpkg.json</summary>

```
{
  "dependencies": [
    "gtest",
    "sfml"
  ]
}

```
</details>
