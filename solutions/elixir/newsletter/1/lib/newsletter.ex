defmodule Newsletter do
  def read_emails(path) do
    path
    |> File.read!()
    |> String.split("\n", trim: true)
  end

  def open_log(path) do
    File.open!(path, [:write])
  end

  def log_sent_email(pid, email) do
    IO.binwrite(pid, "#{email}\n")
  end

  def close_log(pid) do
    File.close(pid)
  end

  def send_newsletter(emails_path, log_path, send_fun) do
    with emails <- read_emails(emails_path),
         file <- open_log(log_path) do
      emails
      |> Stream.filter(&(send_fun.(&1) == :ok))
      |> Enum.each(&log_sent_email(file, &1))

      close_log(file)
    end
  end
end
