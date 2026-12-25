FROM cyberbotics/webots.cloud:R2027a-ubuntu26.04
ARG PROJECT_PATH
RUN mkdir -p $PROJECT_PATH
COPY . $PROJECT_PATH
