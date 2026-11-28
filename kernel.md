# Kernel
- 자원관리 , 하드웨어와 인터페이스 사용자 공간 프로그램에 유용한 수준의 추상화를 제공하는 API를 제공
- 

```
git clone https://git.kernel.org/pub/scm/linux/kernel/git/torvalds/linux.git
cd linux
```
```
--------(사용자공간)
애플레케이션
C라이브러라
---------(커널공간)
시스템 호출 처리기
일반서비스     
장치드라이버
-------- (인터럽터)
하드웨어 
```
```
curl -fLO https://cdn.kernel.org/pub/linux/kernel/v7.x/linux-7.3.6.tar.xz &&
tar -xf linux-7.3.6.tar.xz
```
```
git clone --depth 1 --branch v7.3.6 \
  https://git.kernel.org/pub/scm/linux/kernel/git/stable/linux.git linux-7.3.6-git
```
```
```