## build
```
colcon build --packages-select pkg_01
```

## source
```
source install/setup.bash
```

## 実行

### 動作Nodeを回す
```
cd /home/mechatech/2026DRC
source install/setup.bash
ros2 run pkg_01 tester --ros-args \
  --params-file test_01/pkg_01/config/controller.yaml \
  --params-file test_01/pkg_01/config/omni.yaml
```

### 表示Nodeを回す
```
cd /home/mechatech/2026DRC
source install/setup.bash
ros2 run pkg_01 topic_viewer
```