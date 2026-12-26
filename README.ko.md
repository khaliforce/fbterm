# FbTerm — 트루컬러, SGR 마우스, 한영 키 지원

[English](README.md) · [FbTerm 원본 문서](README)

Linux 텍스트 콘솔에서 24비트 색상과 마우스 휠을 쓰고 오른쪽 Alt로 한영을 전환할 수 있습니다. Debian FbTerm 1.7-5를 기반으로 개선했으며, 기본 브랜치 `feat/tty-korean-color-mouse`에 아래 변경 사항이 들어 있습니다.

## 달라진 점

- **색상** — 밝은 ANSI 색상, 256색 팔레트와 24비트 RGB를 지원합니다. 실제 표시 색상은 프레임버퍼의 색 깊이에 따라 달라집니다. 기존 Linux SGR 38 동작도 유지합니다.
- **마우스** — SGR 마우스 보고를 요청하는 앱에서 클릭, 드래그, 버튼 놓기, 휠을 사용할 수 있습니다. GPM을 통해 기존 마우스 프로토콜도 지원합니다.
- **한영 전환** — 한영 키와 오른쪽 Alt를 각각 Ctrl+Space에 연결할 수 있습니다. 두 설정은 기본적으로 꺼져 있어 AltGr를 그대로 쓸 수 있습니다.
- **제어 문자 처리** — 지원하는 OSC 색상 질의에 응답하고 미지원 제어 문자열을 화면에 출력하지 않습니다. Herdr 단축키를 전환하거나 Codex 검색을 열 때 `1u`, `q` 같은 문자가 남는 문제를 고쳤습니다.
- **Intel 그래픽** — `i915drmfb`에서 프레임버퍼에 쓴 내용이 화면에 제때 반영되도록 수정했습니다.

## 한글 입력

Debian 13에서 벼루 입력기까지 함께 설치하려면 [tty-ko 한국어 안내](https://github.com/khaliforce/tty-ko/blob/main/README.ko.md)를 참고하세요. 이미 Ctrl+Space로 전환하는 입력기를 사용한다면 `~/.fbtermrc`에서 원하는 키를 켜고 FbTerm을 다시 시작하세요.

```ini
hangul-ctrl-space=yes
right-alt-ctrl-space=yes
```

키 매핑에는 Linux 콘솔 설정 권한이 필요합니다. AltGr를 사용한다면 두 번째 설정을 끄세요. 한글 조합은 입력기가 담당합니다.

## 터미널 기능 감지

동봉한 terminfo를 설치하면 자식 셸에 `TERM=fbterm`을 설정하고 256색을 알립니다. 프레임버퍼가 24비트 이상이면 `COLORTERM=truecolor`도 설정합니다. Linux 기능 키 시퀀스는 유지합니다. 항목이 없으면 `linux`를 사용합니다. 직접 호환 모드를 선택하려면 `FBTERM_TERM=linux ./src/fbterm`으로 실행하세요. 원격 장비에 해당 항목이 없다면 `TERM=linux ssh host`로 접속하세요.

## Debian 13 amd64에서 빌드와 테스트

새로 복제한 저장소에서 실행하세요. 반복문은 Debian 빌드 패치를 한 번 적용합니다.

```sh
sudo apt-get install build-essential autoconf automake pkg-config patch libfontconfig-dev libfreetype-dev libgpm-dev libx86-dev ncurses-bin
while read -r p; do patch -p1 --fuzz=0 < "debian/patches/$p" || exit 1; done < debian/patches/series
autoreconf -fi
./configure --enable-gpm
make
make check
tic -x -o "$HOME/.terminfo" terminfo/fbterm
```

`/dev/fb0`에 읽기와 쓰기 권한이 있는 로컬 가상 콘솔에서 `./src/fbterm`을 실행하세요. 마우스를 쓰려면 GPM 서비스가 실행 중이어야 합니다. 기본 기능과 단축키는 [원본 README](README)를 참고하세요.
