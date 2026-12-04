FROM python:3.12-slim
WORKDIR /app
COPY agent ./agent
ENV LLM_PROVIDER=mock PORT=8000
EXPOSE 8000
USER 1000
CMD ["python", "-m", "agent.api"]
