# Ball Window Demo

Win32 API와 C로 만든 창 간 통신 예제입니다. 세 개의 독립된 프로세스가 각각 창을 표시합니다. 첫 번째 창이 공의 위치와 속도를 계산하고 `WM_COPYDATA`로 나머지 두 창에 전달합니다. 별도의 작업 스레드는 사용하지 않습니다.

## 실행 화면

![공의 상태를 세 창에 전달하는 실행 화면](docs/images/ball-windows.png)

실행 중인 세 창을 각각 캡처해 나란히 배치했습니다. 공의 위치에 따라 해당 영역의 창에 공이 표시됩니다.

## 빌드

Windows에서 Visual Studio 2019의 **C++를 사용한 데스크톱 개발** 워크로드와 Windows 10 SDK를 설치하고 `BallWindowDemo/BallWindowDemo.sln`을 엽니다. 원하는 플랫폼과 구성을 선택한 후 솔루션을 빌드합니다. 프로젝트는 v142 도구 집합을 사용합니다.

## 실행

1. 빌드된 `BallSource.exe`, `BallView2.exe`, `BallView3.exe`를 각각 실행합니다. Visual Studio의 시작 프로젝트 설정에서 세 프로젝트를 모두 시작하도록 설정할 수도 있습니다.
2. 창을 나란히 배치하고 **Ball Source** 창을 클릭하면 공이 움직입니다. 수신 창은 송신 창의 상태를 받으면 자동으로 표시합니다. 나중에 실행한 수신 창도 다음 전송부터 상태를 받습니다.
3. 각 창을 닫으면 해당 프로세스가 종료됩니다.

공의 좌표는 세 창을 이어 붙인 가상 영역을 기준으로 계산됩니다. 각 수신 창은 같은 상태를 자기 창의 좌표로 변환해 그립니다. 이 예제는 각 역할의 창이 하나씩 실행되는 것을 전제로 합니다.

## 구조

- `BallWindowDemo/BallSource`: 공의 이동을 계산하고 상태를 전송하는 실행 파일
- `BallWindowDemo/BallView2`, `BallWindowDemo/BallView3`: 상태를 수신해 표시하는 실행 파일
- `BallWindowDemo/shared`: 세 프로젝트가 공유하는 창, 그리기 및 통신 코드

이전 프로젝트 이름 `Project2`, `Project3`, `Project7`은 각각 `BallSource`, `BallView2`, `BallView3`에 대응합니다. 빌드 산출물과 사용자별 Visual Studio 설정은 Git에서 관리하지 않습니다.
